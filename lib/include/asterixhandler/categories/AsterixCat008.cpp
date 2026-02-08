#include "AsterixCat008.h"

AsterixCat008::AsterixCat008()
{
}

AsterixCat008 AsterixCat008::parse(const QByteArray& data)
{
    AsterixCat008 cat;
    cat.m_rawData = data;
    int offset = 0;

    // Step 1: Parse FSPEC
    if (!cat.parseFspec(data, offset)) return cat;

    // FRN 1 — I008/010: Data Source Identifier (SAC/SIC) — 2 bytes
    if (cat.hasField(FRN_DATA_SOURCE_ID)) {
        cat.parseDataSourceId(data, offset);
    }

    // FRN 2 — I008/000: Message Type — 1 byte
    if (cat.hasField(FRN_MESSAGE_TYPE)) {
        if (offset + 1 <= data.size()) {
            cat.m_messageType = static_cast<uint8_t>(data[offset]);
            offset += 1;
        }
    }

    // FRN 3 — I008/020: Vector Qualifier — 1+ bytes (FX extensible)
    // Byte 1: bits 7-5 = ORG (origin), bits 4-2 = Intensity, bit 1 = shading, bit 0 = FX
    if (cat.hasField(FRN_VECTOR_QUALIFIER)) {
        if (offset + 1 <= data.size()) {
            uint8_t qual = static_cast<uint8_t>(data[offset]);
            cat.m_intensity = static_cast<Intensity>((qual >> 2) & 0x07);
            offset += 1;
            // Skip FX extension bytes
            while ((offset <= data.size()) && (qual & 0x01)) {
                qual = static_cast<uint8_t>(data[offset]);
                offset += 1;
            }
        }
    }

    // FRN 4 — I008/036: Sequence of Contour Points (Cartesian) — variable
    // REP field: 1 byte count + N*4 bytes (X,Y pairs)
    if (cat.hasField(FRN_CONTOUR_CARTESIAN)) {
        if (offset + 1 <= data.size()) {
            uint8_t rep = static_cast<uint8_t>(data[offset]);
            offset += 1;
            offset += rep * 4;  // Skip the coordinate pairs
        }
    }

    // FRN 5 — I008/034: Sequence of Polar Vectors — variable
    // REP field: 1 byte count + N*4 bytes (start range, end range, azimuth)
    if (cat.hasField(FRN_POLAR_VECTORS)) {
        if (offset + 1 <= data.size()) {
            uint8_t rep = static_cast<uint8_t>(data[offset]);
            offset += 1;
            if (rep > 0 && offset + 4 <= data.size()) {
                // Parse first polar vector as representative
                uint8_t startR = static_cast<uint8_t>(data[offset]);
                uint8_t endR = static_cast<uint8_t>(data[offset + 1]);
                uint16_t azRaw = (static_cast<uint8_t>(data[offset + 2]) << 8)
                               | static_cast<uint8_t>(data[offset + 3]);
                cat.m_startRange = startR * (1.0 / 128.0);  // NM, LSB = 1/128 NM
                cat.m_endRange = endR * (1.0 / 128.0);
                cat.m_azimuth = azRaw * (360.0 / 65536.0);  // degrees
            }
            offset += rep * 4;
        }
    }

    // FRN 6 — I008/040: Contour Identifier — 2 bytes
    if (cat.hasField(FRN_CONTOUR_ID)) {
        if (offset + 2 <= data.size()) {
            cat.m_contourId = (static_cast<uint8_t>(data[offset]) << 8)
                            | static_cast<uint8_t>(data[offset + 1]);
            offset += 2;
        }
    }

    return cat;
}
