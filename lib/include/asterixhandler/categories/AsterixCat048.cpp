#include "AsterixCat048.h"

AsterixCat048::AsterixCat048()
{
}

AsterixCat048 AsterixCat048::parse(const QByteArray& data)
{
    AsterixCat048 cat;
    cat.m_rawData = data;
    int offset = 0;

    // Step 1: Parse FSPEC
    if (!cat.parseFspec(data, offset)) return cat;

    // === First FSPEC byte (FRN 1-7) ===

    // FRN 1 — I048/010: Data Source Identifier (SAC/SIC) — 2 bytes
    if (cat.hasField(FRN_DATA_SOURCE_ID)) {
        cat.parseDataSourceId(data, offset);
    }

    // FRN 2 — I048/140: Time of Day — 3 bytes (LSB = 1/128 s)
    if (cat.hasField(FRN_TIME_OF_DAY)) {
        cat.parseTimeOfDay(data, offset);
    }

    // FRN 3 — I048/020: Target Report Descriptor — 1+ bytes (FX extensible)
    if (cat.hasField(FRN_TARGET_DESCRIPTOR)) {
        if (offset < data.size()) {
            uint8_t b = static_cast<uint8_t>(data[offset]);
            offset += 1;
            // Skip FX extension bytes
            while (offset < data.size() && (b & 0x01)) {
                b = static_cast<uint8_t>(data[offset]);
                offset += 1;
            }
        }
    }

    // FRN 4 — I048/040: Measured Position in Polar — 4 bytes
    // Rho: 2 bytes unsigned, LSB = 1/256 NM
    // Theta: 2 bytes unsigned, LSB = 360/2^16 degrees
    if (cat.hasField(FRN_POSITION_POLAR)) {
        if (offset + 4 <= data.size()) {
            uint16_t rhoRaw = (static_cast<uint8_t>(data[offset]) << 8)
                            | static_cast<uint8_t>(data[offset + 1]);
            uint16_t thetaRaw = (static_cast<uint8_t>(data[offset + 2]) << 8)
                              | static_cast<uint8_t>(data[offset + 3]);
            cat.m_rho = rhoRaw / 256.0;                     // NM
            cat.m_theta = thetaRaw * (360.0 / 65536.0);     // degrees
            offset += 4;
        }
    }

    // FRN 5 — I048/070: Mode 3/A Code — 2 bytes
    // Bits 11-0: Mode 3/A code in octal representation
    if (cat.hasField(FRN_MODE3A)) {
        if (offset + 2 <= data.size()) {
            cat.m_mode3A = ((static_cast<uint8_t>(data[offset]) & 0x0F) << 8)
                         | static_cast<uint8_t>(data[offset + 1]);
            offset += 2;
        }
    }

    // FRN 6 — I048/090: Flight Level (Mode C) — 2 bytes
    // Signed, LSB = 1/4 FL (= 25 feet)
    if (cat.hasField(FRN_FLIGHT_LEVEL)) {
        if (offset + 2 <= data.size()) {
            int16_t raw = static_cast<int16_t>(
                (static_cast<uint8_t>(data[offset]) << 8) |
                 static_cast<uint8_t>(data[offset + 1]));
            cat.m_flightLevel = raw * 0.25;  // FL units
            offset += 2;
        }
    }

    // FRN 7 — I048/130: Radar Plot Characteristics — variable (compound)
    // Primary subfield indicator + N subfields. Skip for simplicity.
    if (cat.hasField(FRN_PLOT_CHARS)) {
        if (offset < data.size()) {
            uint8_t indicator = static_cast<uint8_t>(data[offset]);
            offset += 1;
            // Count set bits (each = 1-byte subfield) in bits 7..1
            for (int bit = 7; bit >= 1; --bit) {
                if (indicator & (1 << bit)) {
                    offset += 1;  // Each subfield is 1 byte
                }
            }
            // FX bit for additional subfields
            while (offset < data.size() && (indicator & 0x01)) {
                indicator = static_cast<uint8_t>(data[offset]);
                offset += 1;
                for (int bit = 7; bit >= 1; --bit) {
                    if (indicator & (1 << bit)) {
                        offset += 1;
                    }
                }
            }
        }
    }

    // === Second FSPEC byte (FRN 8-14) ===

    // FRN 8 — I048/220: Aircraft Address (ICAO 24-bit) — 3 bytes
    if (cat.hasField(FRN_AIRCRAFT_ADDRESS)) {
        if (offset + 3 <= data.size()) {
            cat.m_aircraftAddress = (static_cast<uint8_t>(data[offset]) << 16)
                                  | (static_cast<uint8_t>(data[offset + 1]) << 8)
                                  |  static_cast<uint8_t>(data[offset + 2]);
            offset += 3;
        }
    }

    // FRN 9 — I048/240: Aircraft Identification (callsign) — 6 bytes
    if (cat.hasField(FRN_AIRCRAFT_ID)) {
        offset += 6;  // Skip callsign for now
    }

    // FRN 10 — I048/250: Mode S MB Data — variable (1 + N*8 bytes)
    if (cat.hasField(FRN_MODE_S_MB)) {
        if (offset < data.size()) {
            uint8_t rep = static_cast<uint8_t>(data[offset]);
            offset += 1;
            offset += rep * 8;  // Skip MB data
        }
    }

    // FRN 11 — I048/161: Track Number — 2 bytes
    if (cat.hasField(FRN_TRACK_NUMBER)) {
        if (offset + 2 <= data.size()) {
            cat.m_trackNumber = ((static_cast<uint8_t>(data[offset]) & 0x0F) << 8)
                              | static_cast<uint8_t>(data[offset + 1]);
            offset += 2;
        }
    }

    // FRN 12 — I048/042: Calculated Position in Cartesian — 4 bytes
    // X: 2 bytes signed, LSB = 1/128 NM
    // Y: 2 bytes signed, LSB = 1/128 NM
    if (cat.hasField(FRN_POSITION_CART)) {
        if (offset + 4 <= data.size()) {
            int16_t x = static_cast<int16_t>(
                (static_cast<uint8_t>(data[offset]) << 8) |
                 static_cast<uint8_t>(data[offset + 1]));
            int16_t y = static_cast<int16_t>(
                (static_cast<uint8_t>(data[offset + 2]) << 8) |
                 static_cast<uint8_t>(data[offset + 3]));
            cat.m_posX = x / 128.0;  // NM
            cat.m_posY = y / 128.0;  // NM
            offset += 4;
        }
    }

    // FRN 13 — I048/200: Calculated Track Velocity (Polar) — 4 bytes
    // Ground Speed: 2 bytes unsigned, LSB = 2^-14 NM/s
    // Heading: 2 bytes unsigned, LSB = 360/2^16 degrees
    if (cat.hasField(FRN_TRACK_VELOCITY)) {
        if (offset + 4 <= data.size()) {
            uint16_t gsRaw = (static_cast<uint8_t>(data[offset]) << 8)
                           | static_cast<uint8_t>(data[offset + 1]);
            uint16_t hdgRaw = (static_cast<uint8_t>(data[offset + 2]) << 8)
                            | static_cast<uint8_t>(data[offset + 3]);
            // Ground speed: LSB = 2^-14 NM/s → knots (×3600)
            cat.m_groundSpeed = gsRaw * (3600.0 / 16384.0);
            cat.m_heading = hdgRaw * (360.0 / 65536.0);
            offset += 4;
        }
    }

    // FRN 14 — I048/170: Track Status — 1+ bytes (FX)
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

    return cat;
}
