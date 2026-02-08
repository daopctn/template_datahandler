#ifndef BASEASTERIXDATAHANDLER_H
#define BASEASTERIXDATAHANDLER_H

#include "ThreadSafeQueue.h"
#include <QByteArray>
#include <QDebug>
#include <cstdint>

/**
 * @brief Base template class for ASTERIX data handling.
 *
 * @tparam TData      Domain data type (e.g., RadarData, FlightData)
 * @tparam TCat       ASTERIX category type with static parse() and getCategoryNumber()
 *                    (e.g., AsterixCat048)
 * @tparam TConverter Converter type implementing IAsterixConverter<TData, TCat>
 *                    (e.g., RadarDataCat48Converter)
 *
 * This is the core engine that handles:
 * - ASTERIX framing (CAT + LEN + data) via state machine
 * - Message parsing via TCat::parse()
 * - Data conversion via TConverter
 * - Thread-safe queue management
 *
 * Users create concrete handlers via type aliases:
 *
 *   using RadarHandler = BaseAsterixDataHandler<RadarData, AsterixCat048,
 *                                               RadarDataCat48Converter>;
 *
 *   ThreadSafeQueue<RadarData> queue;
 *   RadarHandler handler(&queue);
 *   handler.feedData(rawTcpData);
 */
template <typename TData, typename TCat, typename TConverter>
class BaseAsterixDataHandler
{
public:
    explicit BaseAsterixDataHandler(ThreadSafeQueue<TData>* outputQueue)
        : m_outputQueue(outputQueue)
        , m_state(State::WaitingForCat)
        , m_category(0)
        , m_length(0)
        , m_dataLength(0)
    {
    }

    virtual ~BaseAsterixDataHandler() = default;

    /**
     * @brief Feed raw bytes into the parser. Can be called incrementally.
     *
     * Bytes are buffered internally. When a complete ASTERIX data block is
     * assembled, it is automatically parsed, converted, and pushed to queue.
     *
     * @param data  Raw bytes from the transport layer (TCP, UDP, file, etc.)
     */
    void feedData(const QByteArray& data)
    {
        m_buffer.append(data);

        while (!m_buffer.isEmpty()) {
            switch (m_state) {

            case State::WaitingForCat:
                if (m_buffer.size() < 1) return;

                m_category = static_cast<uint8_t>(m_buffer[0]);
                m_buffer.remove(0, 1);
                m_state = State::WaitingForLength;
                break;

            case State::WaitingForLength:
                if (m_buffer.size() < 2) return;

                m_length = (static_cast<uint8_t>(m_buffer[0]) << 8)
                         | static_cast<uint8_t>(m_buffer[1]);
                m_buffer.remove(0, 2);

                if (m_length < 3) {
                    m_state = State::WaitingForCat;
                    break;
                }
                m_dataLength = m_length - 3;

                if (m_dataLength == 0) {
                    onDataBlock(m_category, QByteArray());
                    m_state = State::WaitingForCat;
                } else {
                    m_state = State::WaitingForData;
                }
                break;

            case State::WaitingForData:
                if (m_buffer.size() < m_dataLength) return;

                {
                    QByteArray recordData = m_buffer.left(m_dataLength);
                    onDataBlock(m_category, recordData);
                }
                m_buffer.remove(0, m_dataLength);
                m_state = State::WaitingForCat;
                break;
            }
        }
    }

    /**
     * @brief Reset the parser state machine, discarding any partial data.
     */
    void reset()
    {
        m_state = State::WaitingForCat;
        m_buffer.clear();
        m_category = 0;
        m_length = 0;
        m_dataLength = 0;
    }

    /**
     * @brief Returns the ASTERIX category number this handler processes.
     */
    int categoryNumber() const
    {
        return TCat().getCategoryNumber();
    }

protected:
    /**
     * @brief Called when a complete ASTERIX data block has been parsed from framing.
     *
     * Validates category, parses via TCat::parse(), converts, and pushes to queue.
     * Can be overridden for custom behavior.
     */
    virtual void onDataBlock(uint8_t category, const QByteArray& recordData)
    {
        int expected = TCat().getCategoryNumber();
        if (static_cast<int>(category) != expected) {
            qWarning() << "BaseAsterixDataHandler: expected CAT" << expected
                       << "but received CAT" << category << "- ignoring";
            return;
        }

        auto catObject = TCat::parse(recordData);
        TData domainData = m_converter.convert(catObject);

        if (m_outputQueue) {
            m_outputQueue->push(std::move(domainData));
        }
    }

    TConverter m_converter;
    ThreadSafeQueue<TData>* m_outputQueue;

private:
    enum class State {
        WaitingForCat,
        WaitingForLength,
        WaitingForData
    };

    State m_state;
    QByteArray m_buffer;
    uint8_t m_category;
    uint16_t m_length;
    uint16_t m_dataLength;
};

#endif // BASEASTERIXDATAHANDLER_H
