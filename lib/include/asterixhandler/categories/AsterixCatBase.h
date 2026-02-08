#ifndef ASTERIXCATBASE_H
#define ASTERIXCATBASE_H

#include <QByteArray>
#include <QVector>
#include <QSet>
#include <cstdint>

/**
 * @brief Base class for all ASTERIX category parsers.
 *
 * Provides common ASTERIX functionality:
 * - FSPEC (Field Specification) parsing
 * - Data Source Identifier (SAC/SIC) — present in virtually all categories
 * - Time of Day — present in most categories
 * - Field presence checking via hasField()
 *
 * ASTERIX record structure:
 *   [FSPEC bytes] [Data Item 1] [Data Item 2] ...
 *
 * FSPEC: Each byte has bits 7..1 indicating field presence, bit 0 (FX) = extension flag.
 *        If FX=1, next byte is also FSPEC. FRN (Field Reference Number) starts at 1.
 */
class AsterixCatBase
{
public:
    AsterixCatBase();
    virtual ~AsterixCatBase() = default;

    /** @brief Returns the ASTERIX category number (e.g., 2, 48, 62). */
    virtual int getCategoryNumber() const = 0;

    /** @brief Check if a field (by FRN) is present in the parsed record. */
    bool hasField(int frn) const;

    // --- Common fields present in almost all categories ---

    uint8_t getSac() const { return m_sac; }
    uint8_t getSic() const { return m_sic; }
    double getTimeOfDay() const { return m_timeOfDay; }

    /** @brief Returns the raw record data (without CAT and LEN). */
    const QByteArray& rawData() const { return m_rawData; }

protected:
    /**
     * @brief Parse the FSPEC from the data starting at offset.
     * @param data    The record data (after CAT+LEN)
     * @param offset  Starting offset; updated to point past the FSPEC
     * @return true on success
     */
    bool parseFspec(const QByteArray& data, int& offset);

    /**
     * @brief Parse Data Source Identifier (SAC/SIC) — 2 bytes.
     * @param data    The record data
     * @param offset  Current offset; updated past the field
     */
    void parseDataSourceId(const QByteArray& data, int& offset);

    /**
     * @brief Parse Time of Day — 3 bytes, LSB = 1/128 seconds.
     * @param data    The record data
     * @param offset  Current offset; updated past the field
     */
    void parseTimeOfDay(const QByteArray& data, int& offset);

    /** Mark a FRN as present. */
    void setFieldPresent(int frn);

    // Common fields
    uint8_t m_sac = 0;
    uint8_t m_sic = 0;
    double m_timeOfDay = 0.0;  // seconds since midnight UTC

    QByteArray m_rawData;

private:
    QSet<int> m_presentFields;  // FRNs that are present
};

#endif // ASTERIXCATBASE_H
