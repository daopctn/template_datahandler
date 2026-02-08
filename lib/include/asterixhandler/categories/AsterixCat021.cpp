#include "AsterixCat021.h"

AsterixCat021::AsterixCat021()
{
}

AsterixCat021 AsterixCat021::parse(const QByteArray& data)
{
    AsterixCat021 cat;
    cat.m_rawData = data;
    int offset = 0;

    // Step 1: Parse FSPEC (may span 4+ bytes for CAT 021)
    if (!cat.parseFspec(data, offset)) return cat;

    // === First FSPEC byte (FRN 1-7) ===

    // FRN 1 — I021/010: Data Source Identifier (SAC/SIC) — 2 bytes
    if (cat.hasField(FRN_DATA_SOURCE_ID)) {
        cat.parseDataSourceId(data, offset);
    }

    // FRN 2 — I021/040: Target Report Descriptor — 2+ bytes (FX extensible)
    if (cat.hasField(FRN_TARGET_DESCRIPTOR)) {
        if (offset + 1 <= data.size()) {
            offset += 1;
            // First byte always present, check FX for extensions
            // Second mandatory byte
            if (offset < data.size()) {
                offset += 1;
            }
            // Skip any FX extension bytes from byte 2
            // (simplified: in real impl, check bit 0 of each byte)
        }
    }

    // FRN 3 — I021/161: Track Number — 2 bytes
    if (cat.hasField(FRN_TRACK_NUMBER)) {
        if (offset + 2 <= data.size()) {
            cat.m_trackNumber = static_cast<uint16_t>(
                ((static_cast<uint8_t>(data[offset]) & 0x0F) << 8) |
                 static_cast<uint8_t>(data[offset + 1]));
            offset += 2;
        }
    }

    // FRN 4 — I021/015: Service Identification — 1 byte
    if (cat.hasField(FRN_SERVICE_ID)) {
        offset += 1;  // Skip
    }

    // FRN 5 — I021/071: Time of Applicability for Position — 3 bytes (LSB = 1/128 s)
    if (cat.hasField(FRN_TIME_POSITION)) {
        cat.parseTimeOfDay(data, offset);
    }

    // FRN 6 — I021/130: Position in WGS-84 — 6 bytes
    // Latitude: 3 bytes signed, LSB = 180/2^23 degrees ≈ 0.00002146 degrees
    // Longitude: 3 bytes signed, LSB = 180/2^23 degrees
    if (cat.hasField(FRN_POSITION_WGS84)) {
        if (offset + 6 <= data.size()) {
            // Latitude — 3 bytes signed
            int32_t latRaw = (static_cast<uint8_t>(data[offset]) << 16)
                           | (static_cast<uint8_t>(data[offset + 1]) << 8)
                           |  static_cast<uint8_t>(data[offset + 2]);
            // Sign extend from 24-bit
            if (latRaw & 0x800000) latRaw |= 0xFF000000;
            cat.m_latitude = latRaw * (180.0 / (1 << 23));

            // Longitude — 3 bytes signed
            int32_t lonRaw = (static_cast<uint8_t>(data[offset + 3]) << 16)
                           | (static_cast<uint8_t>(data[offset + 4]) << 8)
                           |  static_cast<uint8_t>(data[offset + 5]);
            if (lonRaw & 0x800000) lonRaw |= 0xFF000000;
            cat.m_longitude = lonRaw * (180.0 / (1 << 23));

            offset += 6;
        }
    }

    // FRN 7 — I021/131: Position in WGS-84 High Res — 8 bytes
    if (cat.hasField(FRN_POSITION_WGS84_HR)) {
        if (offset + 8 <= data.size()) {
            // High-res: 4 bytes lat + 4 bytes lon, LSB = 180/2^31 degrees
            int32_t latRaw = (static_cast<uint8_t>(data[offset]) << 24)
                           | (static_cast<uint8_t>(data[offset + 1]) << 16)
                           | (static_cast<uint8_t>(data[offset + 2]) << 8)
                           |  static_cast<uint8_t>(data[offset + 3]);
            int32_t lonRaw = (static_cast<uint8_t>(data[offset + 4]) << 24)
                           | (static_cast<uint8_t>(data[offset + 5]) << 16)
                           | (static_cast<uint8_t>(data[offset + 6]) << 8)
                           |  static_cast<uint8_t>(data[offset + 7]);
            // Override with higher precision if available
            cat.m_latitude = latRaw * (180.0 / 2147483648.0);  // 2^31
            cat.m_longitude = lonRaw * (180.0 / 2147483648.0);
            offset += 8;
        }
    }

    // === Second FSPEC byte (FRN 8-14) ===

    // FRN 8 — I021/072: Time of Applicability for Velocity — 3 bytes
    if (cat.hasField(FRN_TIME_VELOCITY)) {
        offset += 3;  // Skip
    }

    // FRN 9 — I021/150: Air Speed — 2 bytes
    if (cat.hasField(FRN_AIR_SPEED)) {
        offset += 2;  // Skip
    }

    // FRN 10 — I021/151: True Air Speed — 2 bytes
    if (cat.hasField(FRN_TRUE_AIR_SPEED)) {
        offset += 2;  // Skip
    }

    // FRN 11 — I021/080: Target Address (24-bit ICAO) — 3 bytes
    if (cat.hasField(FRN_TARGET_ADDRESS)) {
        if (offset + 3 <= data.size()) {
            cat.m_targetAddress = (static_cast<uint8_t>(data[offset]) << 16)
                                | (static_cast<uint8_t>(data[offset + 1]) << 8)
                                |  static_cast<uint8_t>(data[offset + 2]);
            offset += 3;
        }
    }

    // FRN 12-14: Time fields — skip
    if (cat.hasField(FRN_TIME_MSG_RX_POS)) offset += 3;
    if (cat.hasField(FRN_TIME_MSG_RX_POS_HR)) offset += 4;
    if (cat.hasField(FRN_TIME_MSG_RX_VEL)) offset += 3;

    // === Third FSPEC byte (FRN 15-21) ===

    // FRN 15 — skip
    if (cat.hasField(FRN_TIME_MSG_RX_VEL_HR)) offset += 4;

    // FRN 16 — I021/140: Geometric Height — 2 bytes (LSB = 6.25 ft)
    if (cat.hasField(FRN_GEOMETRIC_HEIGHT)) {
        if (offset + 2 <= data.size()) {
            int16_t raw = static_cast<int16_t>(
                (static_cast<uint8_t>(data[offset]) << 8) |
                 static_cast<uint8_t>(data[offset + 1]));
            cat.m_geometricHeight = raw * 6.25;  // feet
            offset += 2;
        }
    }

    // FRN 17 — I021/090: Quality Indicators — 1+ bytes (FX)
    if (cat.hasField(FRN_QUALITY_INDICATORS)) {
        if (offset < data.size()) {
            uint8_t b = static_cast<uint8_t>(data[offset]);
            offset += 1;
            while (offset < data.size() && (b & 0x01)) {
                b = static_cast<uint8_t>(data[offset]);
                offset += 1;
            }
        }
    }

    // FRN 18 — I021/210: MOPS Version — 1 byte
    if (cat.hasField(FRN_MOPS_VERSION)) offset += 1;

    // FRN 19 — I021/070: Mode 3/A Code — 2 bytes
    if (cat.hasField(FRN_MODE3A)) offset += 2;

    // FRN 20 — I021/230: Roll Angle — 2 bytes
    if (cat.hasField(FRN_ROLL_ANGLE)) offset += 2;

    // FRN 21 — I021/145: Flight Level — 2 bytes (LSB = 1/4 FL = 25 ft)
    if (cat.hasField(FRN_FLIGHT_LEVEL)) {
        if (offset + 2 <= data.size()) {
            int16_t raw = static_cast<int16_t>(
                (static_cast<uint8_t>(data[offset]) << 8) |
                 static_cast<uint8_t>(data[offset + 1]));
            cat.m_flightLevel = raw * 0.25;  // Flight Level units (FL 350 = 35000 ft)
            offset += 2;
        }
    }

    // === Fourth FSPEC byte (FRN 22-28) ===

    // FRN 22 — I021/152: Magnetic Heading — 2 bytes (LSB = 360/2^16 degrees)
    if (cat.hasField(FRN_MAGNETIC_HEADING)) {
        if (offset + 2 <= data.size()) {
            uint16_t raw = (static_cast<uint8_t>(data[offset]) << 8)
                         | static_cast<uint8_t>(data[offset + 1]);
            cat.m_magneticHeading = raw * (360.0 / 65536.0);
            offset += 2;
        }
    }

    // FRN 23 — skip
    if (cat.hasField(FRN_TARGET_STATUS)) offset += 1;

    // FRN 24-25 — skip vertical rates
    if (cat.hasField(FRN_BARO_VERT_RATE)) offset += 2;
    if (cat.hasField(FRN_GEO_VERT_RATE)) offset += 2;

    // FRN 26 — I021/160: Airborne Ground Vector — 4 bytes
    // Ground Speed: 2 bytes unsigned, LSB = 2^-14 NM/s ≈ 0.22 knots
    // Track Angle: 2 bytes unsigned, LSB = 360/2^16 degrees
    if (cat.hasField(FRN_GROUND_VECTOR)) {
        if (offset + 4 <= data.size()) {
            uint16_t gsRaw = (static_cast<uint8_t>(data[offset]) << 8)
                           | static_cast<uint8_t>(data[offset + 1]);
            uint16_t taRaw = (static_cast<uint8_t>(data[offset + 2]) << 8)
                           | static_cast<uint8_t>(data[offset + 3]);
            // Convert ground speed: LSB = 2^-14 NM/s → knots (1 NM/s = 3600 knots)
            cat.m_groundSpeed = gsRaw * (3600.0 / 16384.0);
            cat.m_trackAngle = taRaw * (360.0 / 65536.0);
            offset += 4;
        }
    }

    return cat;
}
