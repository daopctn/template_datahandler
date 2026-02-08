#include "AsterixCat002.h"

AsterixCat002::AsterixCat002()
{
}

AsterixCat002 AsterixCat002::parse(const QByteArray& data)
{
    AsterixCat002 cat;
    cat.m_rawData = data;
    int offset = 0;

    // Step 1: Parse FSPEC to determine which fields are present
    if (!cat.parseFspec(data, offset)) return cat;

    // Step 2: Parse each field in FRN order (only if present)

    // FRN 1 — I002/010: Data Source Identifier (SAC/SIC) — 2 bytes
    if (cat.hasField(FRN_DATA_SOURCE_ID)) {
        cat.parseDataSourceId(data, offset);
    }

    // FRN 2 — I002/000: Message Type — 1 byte
    if (cat.hasField(FRN_MESSAGE_TYPE)) {
        if (offset + 1 <= data.size()) {
            cat.m_messageType = static_cast<uint8_t>(data[offset]);
            offset += 1;
        }
    }

    // FRN 3 — I002/020: Sector Number — 1 byte
    // LSB = 360/256 degrees ≈ 1.40625 degrees
    if (cat.hasField(FRN_SECTOR_NUMBER)) {
        if (offset + 1 <= data.size()) {
            uint8_t raw = static_cast<uint8_t>(data[offset]);
            cat.m_sectorNumber = raw * (360.0 / 256.0);
            offset += 1;
        }
    }

    // FRN 4 — I002/030: Time of Day — 3 bytes (LSB = 1/128 s)
    if (cat.hasField(FRN_TIME_OF_DAY)) {
        cat.parseTimeOfDay(data, offset);
    }

    // FRN 5 — I002/041: Antenna Rotation Speed — 2 bytes
    // LSB = 1/128 seconds (time for one revolution)
    if (cat.hasField(FRN_ANTENNA_SPEED)) {
        if (offset + 2 <= data.size()) {
            uint16_t raw = (static_cast<uint8_t>(data[offset]) << 8)
                         | static_cast<uint8_t>(data[offset + 1]);
            cat.m_antennaSpeed = raw / 128.0;
            offset += 2;
        }
    }

    // FRN 6 — I002/050: Station Configuration Status (variable length, skip)
    // FRN 7 — I002/060: Station Processing Mode (variable length, skip)
    // These are variable-length fields; in a full implementation, parse them here.

    return cat;
}
