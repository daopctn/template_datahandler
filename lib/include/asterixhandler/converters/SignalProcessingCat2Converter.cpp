#include "SignalProcessingCat2Converter.h"

SignalProcessing SignalProcessingCat2Converter::convert(const AsterixCat002& cat) const
{
    SignalProcessing sp;

    // Extract SAC/SIC — sensor identification
    sp.setSensorId(cat.getSac(), cat.getSic());

    // Extract message type (North Marker, Sector Crossing, etc.)
    sp.setMessageType(cat.getMessageType());

    // Extract sector number — azimuth angle in degrees (0-360)
    sp.setSectorNumber(cat.getSectorNumber());

    // Extract time of day — seconds since midnight UTC
    sp.setTimeOfDay(cat.getTimeOfDay());

    // Extract antenna rotation speed — seconds per revolution
    sp.setAntennaSpeed(cat.getAntennaSpeed());

    return sp;
}

QByteArray SignalProcessingCat2Converter::encode(const SignalProcessing& data) const
{
    // Build ASTERIX CAT 002 data block:
    // [CAT (1)] [LEN (2)] [FSPEC (1+)] [Data Items...]

    QByteArray record;

    // --- Step 1: Build FSPEC ---
    // We'll encode FRN 1 (SAC/SIC), FRN 2 (Message Type), FRN 3 (Sector),
    // FRN 4 (Time of Day), FRN 5 (Antenna Speed)
    // FSPEC byte: bits 7-1 = FRN 1-7, bit 0 = FX
    // FRN 1=bit7, FRN 2=bit6, FRN 3=bit5, FRN 4=bit4, FRN 5=bit3
    uint8_t fspec = 0;
    fspec |= (1 << 7);  // FRN 1: Data Source ID — always present
    fspec |= (1 << 6);  // FRN 2: Message Type
    fspec |= (1 << 5);  // FRN 3: Sector Number
    fspec |= (1 << 4);  // FRN 4: Time of Day
    if (data.antennaSpeed() > 0.0) {
        fspec |= (1 << 3);  // FRN 5: Antenna Speed (optional)
    }
    // FX bit = 0 (no extension)
    record.append(static_cast<char>(fspec));

    // --- Step 2: Encode data items in FRN order ---

    // FRN 1 — I002/010: Data Source Identifier — 2 bytes (SAC + SIC)
    record.append(static_cast<char>(data.sac()));
    record.append(static_cast<char>(data.sic()));

    // FRN 2 — I002/000: Message Type — 1 byte
    record.append(static_cast<char>(data.messageType()));

    // FRN 3 — I002/020: Sector Number — 1 byte
    // Encode: raw = degrees / (360/256) = degrees * 256/360
    uint8_t sectorRaw = static_cast<uint8_t>(data.sectorNumber() * 256.0 / 360.0);
    record.append(static_cast<char>(sectorRaw));

    // FRN 4 — I002/030: Time of Day — 3 bytes (LSB = 1/128 s)
    // Encode: raw = seconds * 128
    uint32_t timeRaw = static_cast<uint32_t>(data.timeOfDay() * 128.0);
    record.append(static_cast<char>((timeRaw >> 16) & 0xFF));
    record.append(static_cast<char>((timeRaw >> 8) & 0xFF));
    record.append(static_cast<char>(timeRaw & 0xFF));

    // FRN 5 — I002/041: Antenna Rotation Speed — 2 bytes (LSB = 1/128 s)
    if (data.antennaSpeed() > 0.0) {
        uint16_t speedRaw = static_cast<uint16_t>(data.antennaSpeed() * 128.0);
        record.append(static_cast<char>((speedRaw >> 8) & 0xFF));
        record.append(static_cast<char>(speedRaw & 0xFF));
    }

    // --- Step 3: Prepend CAT + LEN ---
    QByteArray result;
    uint16_t totalLen = 3 + record.size();  // CAT(1) + LEN(2) + record

    result.append(static_cast<char>(2));  // CAT = 002
    result.append(static_cast<char>((totalLen >> 8) & 0xFF));
    result.append(static_cast<char>(totalLen & 0xFF));
    result.append(record);

    return result;
}
