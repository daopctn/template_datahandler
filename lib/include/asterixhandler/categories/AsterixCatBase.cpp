#include "AsterixCatBase.h"

AsterixCatBase::AsterixCatBase()
{
}

bool AsterixCatBase::hasField(int frn) const
{
    return m_presentFields.contains(frn);
}

void AsterixCatBase::setFieldPresent(int frn)
{
    m_presentFields.insert(frn);
}

bool AsterixCatBase::parseFspec(const QByteArray& data, int& offset)
{
    // FSPEC parsing: each byte has 7 field-presence bits (bits 7..1)
    // and 1 FX (Field Extension) bit (bit 0).
    // FRN starts at 1. First byte: FRN 1..7, second byte: FRN 8..14, etc.

    if (offset >= data.size()) return false;

    int frn = 1;
    while (offset < data.size()) {
        uint8_t fspecByte = static_cast<uint8_t>(data[offset]);
        offset++;

        // Bits 7 down to 1 → FRNs
        for (int bit = 7; bit >= 1; --bit) {
            if (fspecByte & (1 << bit)) {
                setFieldPresent(frn);
            }
            frn++;
        }

        // Bit 0 = FX (extension). If 0, FSPEC ends.
        if (!(fspecByte & 0x01)) {
            break;
        }
    }
    return true;
}

void AsterixCatBase::parseDataSourceId(const QByteArray& data, int& offset)
{
    // Data Source Identifier: 2 bytes — SAC (System Area Code) + SIC (System Identification Code)
    if (offset + 2 > data.size()) return;
    m_sac = static_cast<uint8_t>(data[offset]);
    m_sic = static_cast<uint8_t>(data[offset + 1]);
    offset += 2;
}

void AsterixCatBase::parseTimeOfDay(const QByteArray& data, int& offset)
{
    // Time of Day: 3 bytes unsigned, LSB = 1/128 seconds
    // Range: 0 to 512 seconds (wraps every ~8.5 minutes in raw, but full day with 24-bit)
    // Actually: 24 bits → max 131071.9921875 seconds ≈ 36.4 hours (covers full day)
    if (offset + 3 > data.size()) return;

    uint32_t raw = (static_cast<uint8_t>(data[offset]) << 16)
                 | (static_cast<uint8_t>(data[offset + 1]) << 8)
                 | static_cast<uint8_t>(data[offset + 2]);
    m_timeOfDay = raw / 128.0;  // Convert to seconds
    offset += 3;
}
