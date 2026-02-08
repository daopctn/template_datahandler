#ifndef GENERICDATAHANDLER_H
#define GENERICDATAHANDLER_H

#include "BaseAsterixDataHandler.h"
#include "ThreadSafeQueue.h"
#include <QDebug>
#include <memory>

/**
 * @brief Generic ASTERIX data handler that orchestrates the full pipeline:
 *        Raw bytes → framing → unpacking → conversion → queue.
 *
 * @tparam TData      Domain data type (e.g., RadarData, FlightData)
 * @tparam TUnpacker  Unpacker type with unpack() and expectedCategory() methods
 *                    (e.g., GenericAsterixUnpacker<AsterixCat048>)
 * @tparam TConverter Converter type implementing IAsterixConverter<TData, TCat>
 *                    (e.g., RadarDataCat48Converter)
 *
 * Data flow:
 *   1. feedData(rawBytes) → BaseAsterixDataHandler parses ASTERIX framing
 *   2. On complete data block → TUnpacker::unpack() creates category object
 *   3. TConverter::convert() transforms category object to domain TData
 *   4. Result is pushed to the output ThreadSafeQueue<TData>
 *
 * Usage:
 *   using RadarHandler = GenericDataHandler<RadarData,
 *                                           GenericAsterixUnpacker<AsterixCat048>,
 *                                           RadarDataCat48Converter>;
 *
 *   ThreadSafeQueue<RadarData> queue;
 *   RadarHandler handler(&queue);
 *   handler.feedData(rawTcpData);  // Processes and pushes to queue
 */
template <typename TData, typename TUnpacker, typename TConverter>
class GenericDataHandler
{
public:
    /**
     * @brief Construct handler with an output queue.
     * @param outputQueue  Pointer to queue where converted data will be pushed.
     *                     Must remain valid for the handler's lifetime.
     */
    explicit GenericDataHandler(ThreadSafeQueue<TData>* outputQueue)
        : m_outputQueue(outputQueue)
    {
        // Register the data block callback on the base handler
        m_baseHandler.setDataBlockCallback(
            [this](uint8_t category, const QByteArray& recordData) {
                onDataBlock(category, recordData);
            }
        );
    }

    /**
     * @brief Feed raw bytes from the transport layer (TCP, UDP, file, etc.).
     *
     * Bytes are buffered internally. When complete ASTERIX data blocks are
     * assembled, they are automatically processed through the pipeline.
     */
    void feedData(const QByteArray& rawData)
    {
        m_baseHandler.feedData(rawData);
    }

    /**
     * @brief Reset the handler, discarding any buffered partial data.
     */
    void reset()
    {
        m_baseHandler.reset();
    }

    /**
     * @brief Returns the ASTERIX category number this handler processes.
     */
    int categoryNumber() const
    {
        return m_unpacker.expectedCategory();
    }

private:
    /**
     * @brief Called when BaseAsterixDataHandler has a complete data block.
     *
     * Validates the category, unpacks, converts, and pushes to queue.
     */
    void onDataBlock(uint8_t category, const QByteArray& recordData)
    {
        // Verify the category matches what this handler expects
        int expected = m_unpacker.expectedCategory();
        if (static_cast<int>(category) != expected) {
            qWarning() << "GenericDataHandler: expected CAT" << expected
                       << "but received CAT" << category << "- ignoring";
            return;
        }

        // Step 1: Unpack raw bytes → category object
        auto catObject = m_unpacker.unpack(recordData);

        // Step 2: Convert category object → domain data type
        TData domainData = m_converter.convert(catObject);

        // Step 3: Push to output queue
        if (m_outputQueue) {
            m_outputQueue->push(std::move(domainData));
        }
    }

    BaseAsterixDataHandler m_baseHandler;
    TUnpacker m_unpacker;
    TConverter m_converter;
    ThreadSafeQueue<TData>* m_outputQueue;
};

#endif // GENERICDATAHANDLER_H
