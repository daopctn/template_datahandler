#include "AsterixCat062.h"

// ICAO 6-bit character decoding table (used for callsign in I062/245)
static QChar decodeIcao6bit(uint8_t code)
{
    // ICAO 6-bit encoding: 0=space, 1-26=A-Z, 32-57=0-9, others=space
    if (code == 0) return ' ';
    if (code >= 1 && code <= 26) return QChar('A' + code - 1);
    if (code == 32) return '0';
    if (code >= 33 && code <= 41) return QChar('1' + code - 33);
    return ' ';
}

AsterixCat062::AsterixCat062()
{
}

AsterixCat062 AsterixCat062::parse(const QByteArray& data)
{
    AsterixCat062 cat;
    cat.m_rawData = data;
    int offset = 0;

    // Step 1: Parse FSPEC (may span 3+ bytes)
    if (!cat.parseFspec(data, offset)) return cat;

    // === First FSPEC byte (FRN 1-7) ===

    // FRN 1 — I062/010: Data Source Identifier (SAC/SIC) — 2 bytes
    if (cat.hasField(FRN_DATA_SOURCE_ID)) {
        cat.parseDataSourceId(data, offset);
    }

    // FRN 2 — I062/015: Service Identification — 1 byte
    if (cat.hasField(FRN_SERVICE_ID)) {
        offset += 1;  // Skip
    }

    // FRN 3 — I062/070: Time of Track Information — 3 bytes (LSB = 1/128 s)
    if (cat.hasField(FRN_TIME_OF_TRACK)) {
        cat.parseTimeOfDay(data, offset);
    }

    // FRN 4 — I062/105: Calculated Track Position (WGS-84) — 8 bytes
    // Latitude: 4 bytes signed, LSB = 180/2^25 degrees ≈ 5.364e-6 degrees
    // Longitude: 4 bytes signed, LSB = 180/2^25 degrees
    if (cat.hasField(FRN_POSITION_WGS84)) {
        if (offset + 8 <= data.size()) {
            int32_t latRaw = (static_cast<uint8_t>(data[offset]) << 24)
                           | (static_cast<uint8_t>(data[offset + 1]) << 16)
                           | (static_cast<uint8_t>(data[offset + 2]) << 8)
                           |  static_cast<uint8_t>(data[offset + 3]);
            int32_t lonRaw = (static_cast<uint8_t>(data[offset + 4]) << 24)
                           | (static_cast<uint8_t>(data[offset + 5]) << 16)
                           | (static_cast<uint8_t>(data[offset + 6]) << 8)
                           |  static_cast<uint8_t>(data[offset + 7]);
            cat.m_latitude = latRaw * (180.0 / 33554432.0);   // 2^25
            cat.m_longitude = lonRaw * (180.0 / 33554432.0);
            offset += 8;
        }
    }

    // FRN 5 — I062/100: Calculated Track Position (Cartesian) — 6 bytes
    // X: 3 bytes signed, LSB = 0.5 meters
    // Y: 3 bytes signed, LSB = 0.5 meters
    if (cat.hasField(FRN_POSITION_CARTESIAN)) {
        if (offset + 6 <= data.size()) {
            int32_t x = (static_cast<uint8_t>(data[offset]) << 16)
                      | (static_cast<uint8_t>(data[offset + 1]) << 8)
                      |  static_cast<uint8_t>(data[offset + 2]);
            if (x & 0x800000) x |= 0xFF000000;  // Sign extend

            int32_t y = (static_cast<uint8_t>(data[offset + 3]) << 16)
                      | (static_cast<uint8_t>(data[offset + 4]) << 8)
                      |  static_cast<uint8_t>(data[offset + 5]);
            if (y & 0x800000) y |= 0xFF000000;

            cat.m_posX = x * 0.5;  // meters
            cat.m_posY = y * 0.5;
            offset += 6;
        }
    }

    // FRN 6 — I062/185: Calculated Track Velocity (Cartesian) — 4 bytes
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
            cat.m_velY = vy * 0.25;
            offset += 4;
        }
    }

    // FRN 7 — I062/210: Calculated Acceleration (Cartesian) — 2 bytes
    // Ax: 1 byte signed, LSB = 0.25 m/s²
    // Ay: 1 byte signed, LSB = 0.25 m/s²
    if (cat.hasField(FRN_ACCELERATION)) {
        if (offset + 2 <= data.size()) {
            int8_t ax = static_cast<int8_t>(data[offset]);
            int8_t ay = static_cast<int8_t>(data[offset + 1]);
            cat.m_accX = ax * 0.25;  // m/s²
            cat.m_accY = ay * 0.25;
            offset += 2;
        }
    }

    // === Second FSPEC byte (FRN 8-14) ===

    // FRN 8 — I062/060: Track Mode 3/A — 2 bytes
    if (cat.hasField(FRN_MODE3A)) {
        if (offset + 2 <= data.size()) {
            cat.m_mode3A = ((static_cast<uint8_t>(data[offset]) & 0x0F) << 8)
                         | static_cast<uint8_t>(data[offset + 1]);
            offset += 2;
        }
    }

    // FRN 9 — I062/245: Target Identification — 7 bytes
    // Byte 1: STI (bits 7-6) + spare
    // Bytes 2-7: 8 ICAO 6-bit characters packed in 48 bits
    if (cat.hasField(FRN_TARGET_ID)) {
        if (offset + 7 <= data.size()) {
            offset += 1;  // Skip STI byte

            // Extract 8 characters from 6 bytes (48 bits = 8 × 6-bit chars)
            uint64_t packed = 0;
            for (int i = 0; i < 6; ++i) {
                packed = (packed << 8) | static_cast<uint8_t>(data[offset + i]);
            }
            QString callsign;
            for (int i = 7; i >= 0; --i) {
                uint8_t code = (packed >> (i * 6)) & 0x3F;
                callsign.append(decodeIcao6bit(code));
            }
            cat.m_callsign = callsign.trimmed();
            offset += 6;
        }
    }

    // FRN 10 — I062/380: Aircraft Derived Data — compound (skip)
    if (cat.hasField(FRN_AIRCRAFT_DATA)) {
        // Compound field with sub-field indicator; skip by reading indicator
        if (offset < data.size()) {
            uint8_t ind = static_cast<uint8_t>(data[offset]);
            offset += 1;
            // Skip subfields — simplified (would need full compound parsing)
            while (offset < data.size() && (ind & 0x01)) {
                ind = static_cast<uint8_t>(data[offset]);
                offset += 1;
            }
        }
    }

    // FRN 11 — I062/040: Track Number — 2 bytes
    if (cat.hasField(FRN_TRACK_NUMBER)) {
        if (offset + 2 <= data.size()) {
            cat.m_trackNumber = (static_cast<uint8_t>(data[offset]) << 8)
                              | static_cast<uint8_t>(data[offset + 1]);
            offset += 2;
        }
    }

    // FRN 12 — I062/080: Track Status — 1+ bytes (FX)
    if (cat.hasField(FRN_TRACK_STATUS)) {
        if (offset < data.size()) {
            uint8_t b = static_cast<uint8_t>(data[offset]);
            offset += 1;
            while (offset < data.size() && (b & 0x01)) {
                b = static_cast<uint8_t>(data[offset]);
                offset += 1;
            }
        }
    }

    // FRN 13 — I062/290: System Track Update Ages — compound (skip)
    if (cat.hasField(FRN_UPDATE_AGES)) {
        if (offset < data.size()) {
            uint8_t ind = static_cast<uint8_t>(data[offset]);
            offset += 1;
            while (offset < data.size() && (ind & 0x01)) {
                ind = static_cast<uint8_t>(data[offset]);
                offset += 1;
            }
        }
    }

    // FRN 14 — I062/200: Mode of Movement — 1 byte
    if (cat.hasField(FRN_MODE_OF_MOVEMENT)) {
        offset += 1;
    }

    // === Third FSPEC byte (FRN 15-21) ===

    // FRN 15 — I062/295: Track Data Ages — compound (skip)
    if (cat.hasField(FRN_TRACK_DATA_AGES)) {
        if (offset < data.size()) {
            uint8_t ind = static_cast<uint8_t>(data[offset]);
            offset += 1;
            while (offset < data.size() && (ind & 0x01)) {
                ind = static_cast<uint8_t>(data[offset]);
                offset += 1;
            }
        }
    }

    // FRN 16 — I062/136: Measured Flight Level — 2 bytes (LSB = 1/4 FL)
    if (cat.hasField(FRN_MEASURED_FL)) {
        if (offset + 2 <= data.size()) {
            int16_t raw = static_cast<int16_t>(
                (static_cast<uint8_t>(data[offset]) << 8) |
                 static_cast<uint8_t>(data[offset + 1]));
            cat.m_measuredFL = raw * 0.25;  // FL
            offset += 2;
        }
    }

    // FRN 17 — I062/130: Calculated Track Barometric Altitude — 2 bytes
    // LSB = 1/4 FL (= 25 ft)
    if (cat.hasField(FRN_BARO_ALTITUDE)) {
        if (offset + 2 <= data.size()) {
            int16_t raw = static_cast<int16_t>(
                (static_cast<uint8_t>(data[offset]) << 8) |
                 static_cast<uint8_t>(data[offset + 1]));
            cat.m_baroAltitude = raw * 0.25;  // FL
            offset += 2;
        }
    }

    // FRN 18 — I062/135: Calculated Track Geometric Altitude — 2 bytes
    // LSB = 6.25 ft
    if (cat.hasField(FRN_GEO_ALTITUDE)) {
        if (offset + 2 <= data.size()) {
            int16_t raw = static_cast<int16_t>(
                (static_cast<uint8_t>(data[offset]) << 8) |
                 static_cast<uint8_t>(data[offset + 1]));
            cat.m_geoAltitude = raw * 6.25;  // feet
            offset += 2;
        }
    }

    // FRN 19 — I062/220: Calculated Rate of Climb/Descent — 2 bytes
    // LSB = 6.25 ft/min
    if (cat.hasField(FRN_RATE_OF_CLIMB)) {
        if (offset + 2 <= data.size()) {
            int16_t raw = static_cast<int16_t>(
                (static_cast<uint8_t>(data[offset]) << 8) |
                 static_cast<uint8_t>(data[offset + 1]));
            cat.m_rateOfClimb = raw * 6.25;  // ft/min
            offset += 2;
        }
    }

    return cat;
}
