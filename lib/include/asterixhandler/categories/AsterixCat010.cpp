#include "AsterixCat010.h"

AsterixCat010::AsterixCat010()
{
}

AsterixCat010 AsterixCat010::parse(const QByteArray& data)
{
    AsterixCat010 cat;
    cat.m_rawData = data;
    int offset = 0;

    // Step 1: Parse FSPEC
    if (!cat.parseFspec(data, offset)) return cat;

    // FRN 1 — I010/010: Data Source Identifier (SAC/SIC) — 2 bytes
    if (cat.hasField(FRN_DATA_SOURCE_ID)) {
        cat.parseDataSourceId(data, offset);
    }

    // FRN 2 — I010/000: Message Type — 1 byte
    if (cat.hasField(FRN_MESSAGE_TYPE)) {
        if (offset + 1 <= data.size()) {
            cat.m_messageType = static_cast<uint8_t>(data[offset]);
            offset += 1;
        }
    }

    // FRN 3 — I010/020: Target Report Descriptor — 1+ bytes (FX extensible)
    // Byte 1: bits 7-5 = TYP (detection type), bits 4-3 = DCR/CHN, bit 0 = FX
    if (cat.hasField(FRN_TARGET_DESCRIPTOR)) {
        if (offset + 1 <= data.size()) {
            uint8_t desc = static_cast<uint8_t>(data[offset]);
            cat.m_detectionMode = static_cast<DetectionMode>((desc >> 5) & 0x07);
            offset += 1;
            // Skip FX extension bytes
            while (offset < data.size() && (desc & 0x01)) {
                desc = static_cast<uint8_t>(data[offset]);
                offset += 1;
            }
        }
    }

    // FRN 4 — I010/140: Time of Day — 3 bytes (LSB = 1/128 s)
    if (cat.hasField(FRN_TIME_OF_DAY)) {
        cat.parseTimeOfDay(data, offset);
    }

    // FRN 5 — I010/041: Position in WGS-84 — 8 bytes
    // Latitude: 4 bytes signed, LSB = 180/2^31 degrees
    // Longitude: 4 bytes signed, LSB = 180/2^31 degrees
    if (cat.hasField(FRN_POSITION_WGS84)) {
        offset += 8;  // Skip — we use Cartesian for this category
    }

    // FRN 6 — I010/040: Measured Position in Polar — 4 bytes
    // Rho: 2 bytes unsigned, LSB = 1 meter
    // Theta: 2 bytes unsigned, LSB = 360/2^16 degrees
    if (cat.hasField(FRN_POSITION_POLAR)) {
        offset += 4;  // Skip — we use Cartesian
    }

    // FRN 7 — I010/042: Position in Cartesian — 4 bytes
    // X: 2 bytes signed, LSB = 1 meter
    // Y: 2 bytes signed, LSB = 1 meter
    if (cat.hasField(FRN_POSITION_CARTESIAN)) {
        if (offset + 4 <= data.size()) {
            int16_t x = static_cast<int16_t>(
                (static_cast<uint8_t>(data[offset]) << 8) |
                 static_cast<uint8_t>(data[offset + 1]));
            int16_t y = static_cast<int16_t>(
                (static_cast<uint8_t>(data[offset + 2]) << 8) |
                 static_cast<uint8_t>(data[offset + 3]));
            cat.m_posX = static_cast<double>(x);  // meters
            cat.m_posY = static_cast<double>(y);  // meters
            offset += 4;
        }
    }

    // FRN 8 — I010/200: Calculated Track Velocity (Polar) — 4 bytes
    if (cat.hasField(FRN_VELOCITY_POLAR)) {
        offset += 4;  // Skip — we use Cartesian velocity
    }

    // FRN 9 — I010/202: Calculated Track Velocity (Cartesian) — 4 bytes
    // Vx: 2 bytes signed, LSB = 0.25 m/s
    // Vy: 2 bytes signed, LSB = 0.25 m/s
    if (cat.hasField(FRN_VELOCITY_CARTESIAN)) {
        if (offset + 4 <= data.size()) {
            int16_t vx = static_cast<int16_t>(
                (static_cast<uint8_t>(data[offset]) << 8) |
                 static_cast<uint8_t>(data[offset + 1]));
            int16_t vy = static_cast<int16_t>(
                (static_cast<uint8_t>(data[offset + 2]) << 8) |
                 static_cast<uint8_t>(data[offset + 3]));
            cat.m_velX = vx * 0.25;  // m/s
            cat.m_velY = vy * 0.25;  // m/s
            offset += 4;
        }
    }

    // FRN 10 — I010/161: Track Number — 2 bytes
    if (cat.hasField(FRN_TRACK_NUMBER)) {
        if (offset + 2 <= data.size()) {
            cat.m_trackNumber = (static_cast<uint8_t>(data[offset]) << 8)
                              | static_cast<uint8_t>(data[offset + 1]);
            offset += 2;
        }
    }

    return cat;
}
