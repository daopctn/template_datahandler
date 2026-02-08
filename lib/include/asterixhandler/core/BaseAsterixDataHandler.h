#ifndef BASEASTERIXDATAHANDLER_H
#define BASEASTERIXDATAHANDLER_H

#include <QByteArray>
#include <functional>
#include <cstdint>

/**
 * @brief Core engine that parses raw ASTERIX byte streams into individual data blocks.
 *
 * ASTERIX data block framing:
 *   [CAT (1 byte)] [LEN (2 bytes, big-endian)] [Record(s) data (LEN-3 bytes)]
 *
 * This class implements a state machine that:
 *   1. Reads the CAT byte
 *   2. Reads the 2-byte length field (big-endian, includes CAT+LEN+data)
 *   3. Reads (LEN-3) bytes of record data
 *   4. Emits the complete data block via a callback
 *   5. Resets and waits for the next block
 *
 * Feed raw bytes (from TCP, UDP, file, etc.) via feedData().
 * Register a callback via setDataBlockCallback() to receive parsed blocks.
 */
class BaseAsterixDataHandler
{
public:
    /**
     * @brief Callback signature: (category, recordData)
     *   category   — ASTERIX category number (1-255)
     *   recordData — the record data bytes (without CAT and LEN)
     */
    using DataBlockCallback = std::function<void(uint8_t category, const QByteArray& recordData)>;

    BaseAsterixDataHandler();
    ~BaseAsterixDataHandler() = default;

    /**
     * @brief Set the callback invoked when a complete ASTERIX data block is parsed.
     */
    void setDataBlockCallback(DataBlockCallback callback);

    /**
     * @brief Feed raw bytes into the parser. Can be called incrementally.
     *
     * Bytes are buffered internally. When a complete data block is assembled,
     * the callback is invoked and the parser resets for the next block.
     *
     * @param data  Raw bytes from the transport layer
     */
    void feedData(const QByteArray& data);

    /**
     * @brief Reset the parser state machine, discarding any partial data.
     */
    void reset();

private:
    enum class State {
        WaitingForCat,      // Waiting for the 1-byte category
        WaitingForLength,   // Waiting for the 2-byte length
        WaitingForData      // Waiting for (length-3) bytes of record data
    };

    State m_state;
    QByteArray m_buffer;
    uint8_t m_category;
    uint16_t m_length;       // Total length including CAT + LEN
    uint16_t m_dataLength;   // Length of record data = m_length - 3
    DataBlockCallback m_callback;
};

#endif // BASEASTERIXDATAHANDLER_H
