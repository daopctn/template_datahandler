#include "FlightDataCat21Converter.h"
#include <QtMath>

FlightData FlightDataCat21Converter::convert(const AsterixCat021& cat) const
{
    FlightData fd;

    // Target Address — 24-bit ICAO aircraft address
    fd.setTargetAddress(cat.getTargetAddress());

    // Position — WGS-84 latitude/longitude in degrees
    fd.setPosition(cat.getLatitude(), cat.getLongitude());

    // Velocity — ground speed (knots) and track angle (degrees)
    fd.setVelocity(cat.getGroundSpeed(), cat.getTrackAngle());

    // Flight Level — FL units (FL 350 = 35000 ft)
    fd.setFlightLevel(cat.getFlightLevel());

    // Geometric Height — feet above WGS-84 ellipsoid
    fd.setGeometricHeight(cat.getGeometricHeight());

    // Timestamp — seconds since midnight UTC
    fd.setTimestamp(cat.getTimeOfDay());

    // Track Number
    fd.setTrackNumber(cat.getTrackNumber());

    return fd;
}

QByteArray FlightDataCat21Converter::encode(const FlightData& data) const
{
    QByteArray record;

    // --- FSPEC ---
    // We need 4 FSPEC bytes to reach all our fields:
    //
    // Byte 1 (FRN 1-7):  FRN1=SAC/SIC, FRN3=TrackNum, FRN5=TimePos, FRN6=PosWGS84
    // Byte 2 (FRN 8-14):  FRN11=TargetAddr
    // Byte 3 (FRN 15-21): FRN21=FlightLevel
    // Byte 4 (FRN 22-28): FRN26=GroundVector

    // Byte 1: FRN1(bit7), skip2(0), FRN3(bit5), skip4(0), FRN5(bit3), FRN6(bit2), skip7(0), FX=1
    uint8_t fspec1 = 0;
    fspec1 |= (1 << 7);  // FRN 1: Data Source ID
    fspec1 |= (1 << 5);  // FRN 3: Track Number
    fspec1 |= (1 << 3);  // FRN 5: Time of Applicability for Position
    fspec1 |= (1 << 2);  // FRN 6: Position WGS-84
    fspec1 |= 0x01;      // FX = 1 (extension follows)
    record.append(static_cast<char>(fspec1));

    // Byte 2: skip8-10(0), FRN11(bit4), skip12-14(0), FX=1
    uint8_t fspec2 = 0;
    fspec2 |= (1 << 4);  // FRN 11: Target Address
    fspec2 |= 0x01;      // FX = 1
    record.append(static_cast<char>(fspec2));

    // Byte 3: skip15-20(0), FRN21(bit1), FX=1
    uint8_t fspec3 = 0;
    fspec3 |= (1 << 1);  // FRN 21: Flight Level
    fspec3 |= 0x01;      // FX = 1
    record.append(static_cast<char>(fspec3));

    // Byte 4: skip22-25(0), FRN26(bit2), skip27-28(0), FX=0
    uint8_t fspec4 = 0;
    fspec4 |= (1 << 2);  // FRN 26: Ground Vector
    record.append(static_cast<char>(fspec4));

    // --- Data items in FRN order ---

    // FRN 1 — I021/010: SAC/SIC — 2 bytes (use 0/0 since FlightData doesn't store SAC/SIC)
    record.append(static_cast<char>(0));
    record.append(static_cast<char>(0));

    // FRN 3 — I021/161: Track Number — 2 bytes (bits 11-0)
    record.append(static_cast<char>((data.trackNumber() >> 8) & 0x0F));
    record.append(static_cast<char>(data.trackNumber() & 0xFF));

    // FRN 5 — I021/071: Time of Applicability — 3 bytes (LSB = 1/128 s)
    uint32_t timeRaw = static_cast<uint32_t>(data.timestamp() * 128.0);
    record.append(static_cast<char>((timeRaw >> 16) & 0xFF));
    record.append(static_cast<char>((timeRaw >> 8) & 0xFF));
    record.append(static_cast<char>(timeRaw & 0xFF));

    // FRN 6 — I021/130: Position WGS-84 — 6 bytes
    // Latitude: 3 bytes signed, LSB = 180/2^23 degrees
    int32_t latRaw = static_cast<int32_t>(data.latitude() / (180.0 / (1 << 23)));
    record.append(static_cast<char>((latRaw >> 16) & 0xFF));
    record.append(static_cast<char>((latRaw >> 8) & 0xFF));
    record.append(static_cast<char>(latRaw & 0xFF));

    // Longitude: 3 bytes signed, LSB = 180/2^23 degrees
    int32_t lonRaw = static_cast<int32_t>(data.longitude() / (180.0 / (1 << 23)));
    record.append(static_cast<char>((lonRaw >> 16) & 0xFF));
    record.append(static_cast<char>((lonRaw >> 8) & 0xFF));
    record.append(static_cast<char>(lonRaw & 0xFF));

    // FRN 11 — I021/080: Target Address — 3 bytes (24-bit ICAO)
    record.append(static_cast<char>((data.targetAddress() >> 16) & 0xFF));
    record.append(static_cast<char>((data.targetAddress() >> 8) & 0xFF));
    record.append(static_cast<char>(data.targetAddress() & 0xFF));

    // FRN 21 — I021/145: Flight Level — 2 bytes (LSB = 1/4 FL)
    int16_t flRaw = static_cast<int16_t>(data.flightLevel() / 0.25);
    record.append(static_cast<char>((flRaw >> 8) & 0xFF));
    record.append(static_cast<char>(flRaw & 0xFF));

    // FRN 26 — I021/160: Ground Vector — 4 bytes
    // Ground Speed: 2 bytes unsigned, LSB = 2^-14 NM/s
    // Encode: raw = knots / (3600 / 16384)
    uint16_t gsRaw = static_cast<uint16_t>(data.groundSpeed() * 16384.0 / 3600.0);
    record.append(static_cast<char>((gsRaw >> 8) & 0xFF));
    record.append(static_cast<char>(gsRaw & 0xFF));

    // Track Angle: 2 bytes unsigned, LSB = 360/2^16 degrees
    uint16_t taRaw = static_cast<uint16_t>(data.heading() * 65536.0 / 360.0);
    record.append(static_cast<char>((taRaw >> 8) & 0xFF));
    record.append(static_cast<char>(taRaw & 0xFF));

    // --- Prepend CAT + LEN ---
    QByteArray result;
    uint16_t totalLen = 3 + record.size();
    result.append(static_cast<char>(21));  // CAT = 021
    result.append(static_cast<char>((totalLen >> 8) & 0xFF));
    result.append(static_cast<char>(totalLen & 0xFF));
    result.append(record);

    return result;
}
