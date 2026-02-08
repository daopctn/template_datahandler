#include "SignalProcessingCat8Converter.h"

SignalProcessing SignalProcessingCat8Converter::convert(const AsterixCat008& cat) const
{
    SignalProcessing sp;

    // SAC/SIC — sensor identification
    sp.setSensorId(cat.getSac(), cat.getSic());

    // Time of day — seconds since midnight UTC
    sp.setTimeOfDay(cat.getTimeOfDay());

    // Message type
    sp.setMessageType(cat.getMessageType());

    // Weather intensity → mapped to detection mode field
    // 0=Light, 1=Moderate, 2=Heavy, 3=VeryHeavy
    sp.setDetectionMode(static_cast<uint8_t>(cat.getIntensity()));

    // Polar vector range → mapped to target position (startRange, endRange)
    // These represent the radial extent of the weather echo in NM
    sp.setTargetPosition(cat.getStartRange(), cat.getEndRange());

    // Azimuth → mapped to sector number
    sp.setSectorNumber(cat.getAzimuth());

    return sp;
}

QByteArray SignalProcessingCat8Converter::encode(const SignalProcessing& data) const
{
    QByteArray record;

    // --- FSPEC ---
    // FRN 1 (SAC/SIC), FRN 2 (Msg Type), FRN 3 (Vector Qualifier),
    // FRN 4 (skip), FRN 5 (Polar Vectors)
    // Byte 1: FRN 1=bit7, FRN 2=bit6, FRN 3=bit5, FRN 4=bit4(0), FRN 5=bit3
    uint8_t fspec = 0;
    fspec |= (1 << 7);  // FRN 1: Data Source ID
    fspec |= (1 << 6);  // FRN 2: Message Type
    fspec |= (1 << 5);  // FRN 3: Vector Qualifier
    // FRN 4 = 0 (no Cartesian contour points)
    fspec |= (1 << 3);  // FRN 5: Polar Vectors
    record.append(static_cast<char>(fspec));

    // FRN 1 — I008/010: SAC/SIC — 2 bytes
    record.append(static_cast<char>(data.sac()));
    record.append(static_cast<char>(data.sic()));

    // FRN 2 — I008/000: Message Type — 1 byte
    record.append(static_cast<char>(data.messageType()));

    // FRN 3 — I008/020: Vector Qualifier — 1 byte
    // bits 4-2: intensity, bit 0: FX=0
    uint8_t qualifier = (data.detectionMode() & 0x07) << 2;
    record.append(static_cast<char>(qualifier));

    // FRN 5 — I008/034: Polar Vectors — REP (1 byte count) + N*4 bytes
    // Encode 1 polar vector: startRange, endRange, azimuth
    record.append(static_cast<char>(1));  // REP = 1 vector

    // Start range: LSB = 1/128 NM
    uint8_t startR = static_cast<uint8_t>(data.positionX() * 128.0);
    uint8_t endR = static_cast<uint8_t>(data.positionY() * 128.0);
    // Azimuth: LSB = 360/65536 degrees
    uint16_t azRaw = static_cast<uint16_t>(data.sectorNumber() * 65536.0 / 360.0);

    record.append(static_cast<char>(startR));
    record.append(static_cast<char>(endR));
    record.append(static_cast<char>((azRaw >> 8) & 0xFF));
    record.append(static_cast<char>(azRaw & 0xFF));

    // --- Prepend CAT + LEN ---
    QByteArray result;
    uint16_t totalLen = 3 + record.size();
    result.append(static_cast<char>(8));  // CAT = 008
    result.append(static_cast<char>((totalLen >> 8) & 0xFF));
    result.append(static_cast<char>(totalLen & 0xFF));
    result.append(record);

    return result;
}
