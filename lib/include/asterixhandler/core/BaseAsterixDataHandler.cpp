#include "BaseAsterixDataHandler.h"

BaseAsterixDataHandler::BaseAsterixDataHandler()
    : m_state(State::WaitingForCat)
    , m_category(0)
    , m_length(0)
    , m_dataLength(0)
{
}

void BaseAsterixDataHandler::setDataBlockCallback(DataBlockCallback callback)
{
    m_callback = std::move(callback);
}

void BaseAsterixDataHandler::feedData(const QByteArray& data)
{
    m_buffer.append(data);

    // Process as much of the buffer as possible
    while (!m_buffer.isEmpty()) {
        switch (m_state) {

        case State::WaitingForCat:
            // Need at least 1 byte for the category
            if (m_buffer.size() < 1) return;

            m_category = static_cast<uint8_t>(m_buffer[0]);
            m_buffer.remove(0, 1);
            m_state = State::WaitingForLength;
            break;

        case State::WaitingForLength:
            // Need 2 bytes for the length field (big-endian)
            if (m_buffer.size() < 2) return;

            m_length = (static_cast<uint8_t>(m_buffer[0]) << 8)
                     | static_cast<uint8_t>(m_buffer[1]);
            m_buffer.remove(0, 2);

            // Length includes CAT(1) + LEN(2) + data, so data = length - 3
            if (m_length < 3) {
                // Invalid length, reset
                m_state = State::WaitingForCat;
                break;
            }
            m_dataLength = m_length - 3;

            if (m_dataLength == 0) {
                // Empty record (unusual but valid), emit immediately
                if (m_callback) {
                    m_callback(m_category, QByteArray());
                }
                m_state = State::WaitingForCat;
            } else {
                m_state = State::WaitingForData;
            }
            break;

        case State::WaitingForData:
            // Need m_dataLength bytes for the record data
            if (m_buffer.size() < m_dataLength) return;

            if (m_callback) {
                QByteArray recordData = m_buffer.left(m_dataLength);
                m_callback(m_category, recordData);
            }
            m_buffer.remove(0, m_dataLength);
            m_state = State::WaitingForCat;
            break;
        }
    }
}

void BaseAsterixDataHandler::reset()
{
    m_state = State::WaitingForCat;
    m_buffer.clear();
    m_category = 0;
    m_length = 0;
    m_dataLength = 0;
}
