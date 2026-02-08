#include "SignalProcessingCat10Converter.h"

SignalProcessing SignalProcessingCat10Converter::convert(const AsterixCat010& cat) const
{
    SignalProcessing sp;

    // SAC/SIC — sensor identification
    sp.setSensorId(cat.getSac(), cat.getSic());

    // Time of day — seconds since midnight UTC
    sp.setTimeOfDay(cat.getTimeOfDay());

    // Message type
    sp.setMessageType(cat.getMessageType());

    // Cartesian position — X/Y in meters
    // NOTE: CAT 010 uses Cartesian (meters) while CAT 002 has no position.
    // This is the key architectural difference.
    sp.setTargetPosition(cat.getPositionX(), cat.getPositionY());

    // Detection mode — PSR(0), SSR(1), Combined(2), MLAT(3)
    sp.setDetectionMode(static_cast<uint8_t>(cat.getDetectionMode()));

    return sp;
}

QByteArray SignalProcessingCat10Converter::encode(const SignalProcessing& data) const
{
    QByteArray record;

    // --- FSPEC ---
    // We encode: FRN 1 (SAC/SIC), FRN 2 (Msg Type), FRN 3 (Target Descriptor),
    //            FRN 4 (Time of Day), FRN 7 (Position Cartesian)
    // Byte 1: FRN1=bit7, FRN2=bit6, FRN3=bit5, FRN4=bit4, FRN5=0, FRN6=0, FRN7=bit1, FX=0
    uint8_t fspec = 0;
    fspec |= (1 << 7);  // FRN 1: Data Source ID
    fspec |= (1 << 6);  // FRN 2: Message Type
    fspec |= (1 << 5);  // FRN 3: Target Report Descriptor
    fspec |= (1 << 4);  // FRN 4: Time of Day
    // FRN 5, 6 = 0 (skip WGS-84 and Polar)
    fspec |= (1 << 1);  // FRN 7: Position in Cartesian
    record.append(static_cast<char>(fspec));

    // FRN 1 — I010/010: SAC/SIC — 2 bytes
    record.append(static_cast<char>(data.sac()));
    record.append(static_cast<char>(data.sic()));

    // FRN 2 — I010/000: Message Type — 1 byte
    record.append(static_cast<char>(data.messageType()));

    // FRN 3 — I010/020: Target Report Descriptor — 1 byte
    // bits 7-5: detection mode (TYP), FX=0
    uint8_t descriptor = (data.detectionMode() & 0x07) << 5;
    record.append(static_cast<char>(descriptor));

    // FRN 4 — I010/140: Time of Day — 3 bytes (LSB = 1/128 s)
    uint32_t timeRaw = static_cast<uint32_t>(data.timeOfDay() * 128.0);
    record.append(static_cast<char>((timeRaw >> 16) & 0xFF));
    record.append(static_cast<char>((timeRaw >> 8) & 0xFF));
    record.append(static_cast<char>(timeRaw & 0xFF));

    // FRN 7 — I010/042: Position in Cartesian — 4 bytes
    // X: 2 bytes signed, LSB = 1 meter
    // Y: 2 bytes signed, LSB = 1 meter
    int16_t x = static_cast<int16_t>(data.positionX());
    int16_t y = static_cast<int16_t>(data.positionY());
    record.append(static_cast<char>((x >> 8) & 0xFF));
    record.append(static_cast<char>(x & 0xFF));
    record.append(static_cast<char>((y >> 8) & 0xFF));
    record.append(static_cast<char>(y & 0xFF));

    // --- Prepend CAT + LEN ---
    QByteArray result;
    uint16_t totalLen = 3 + record.size();
    result.append(static_cast<char>(10));  // CAT = 010
    result.append(static_cast<char>((totalLen >> 8) & 0xFF));
    result.append(static_cast<char>(totalLen & 0xFF));
    result.append(record);

    return result;
}
