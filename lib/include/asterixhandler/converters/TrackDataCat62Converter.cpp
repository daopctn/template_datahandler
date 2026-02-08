#include "TrackDataCat62Converter.h"

TrackData TrackDataCat62Converter::convert(const AsterixCat062& cat) const
{
    TrackData td;

    // Sensor identification
    td.setSensorId(cat.getSac(), cat.getSic());

    // Timestamp — seconds since midnight UTC
    td.setTimestamp(cat.getTimeOfDay());

    // Position WGS-84 — latitude/longitude in degrees
    td.setPositionWGS84(cat.getLatitude(), cat.getLongitude());

    // Position Cartesian — X/Y in meters
    td.setPositionCartesian(cat.getPositionX(), cat.getPositionY());

    // Velocity — Vx/Vy in m/s
    td.setVelocity(cat.getVelocityX(), cat.getVelocityY());

    // Acceleration — Ax/Ay in m/s²
    td.setAcceleration(cat.getAccelerationX(), cat.getAccelerationY());

    // Track number
    td.setTrackNumber(cat.getTrackNumber());

    // Mode 3/A squawk code
    td.setMode3A(cat.getMode3A());

    // Callsign (from Target Identification)
    td.setCallsign(cat.getCallsign());

    // Altitude fields
    td.setMeasuredFlightLevel(cat.getMeasuredFlightLevel());
    td.setBarometricAltitude(cat.getBarometricAltitude());
    td.setGeometricAltitude(cat.getGeometricAltitude());

    // Rate of climb/descent
    td.setRateOfClimb(cat.getRateOfClimb());

    return td;
}

QByteArray TrackDataCat62Converter::encode(const TrackData& data) const
{
    QByteArray record;

    // --- FSPEC ---
    // CAT 062 has many fields. We encode the most important ones:
    //
    // Byte 1 (FRN 1-7): FRN1=SAC/SIC, FRN3=Time, FRN4=PosWGS84,
    //                    FRN5=PosCart, FRN6=Velocity, FRN7=Acceleration
    // Byte 2 (FRN 8-14): FRN8=Mode3A, FRN11=TrackNum
    // Byte 3 (FRN 15-21): FRN16=MeasuredFL, FRN17=BaroAlt, FRN18=GeoAlt, FRN19=RoC

    uint8_t fspec1 = 0;
    fspec1 |= (1 << 7);  // FRN 1: Data Source ID
    // FRN 2 = 0 (Service ID — skip)
    fspec1 |= (1 << 5);  // FRN 3: Time of Track
    fspec1 |= (1 << 4);  // FRN 4: Position WGS-84
    fspec1 |= (1 << 3);  // FRN 5: Position Cartesian
    fspec1 |= (1 << 2);  // FRN 6: Velocity Cartesian
    fspec1 |= (1 << 1);  // FRN 7: Acceleration
    fspec1 |= 0x01;      // FX = 1
    record.append(static_cast<char>(fspec1));

    uint8_t fspec2 = 0;
    fspec2 |= (1 << 7);  // FRN 8: Mode 3/A
    // FRN 9 = 0 (Target ID — skip for encode simplicity)
    // FRN 10 = 0 (Aircraft Derived Data)
    fspec2 |= (1 << 4);  // FRN 11: Track Number
    // FRN 12-14 = 0
    fspec2 |= 0x01;      // FX = 1
    record.append(static_cast<char>(fspec2));

    uint8_t fspec3 = 0;
    // FRN 15 = 0
    fspec3 |= (1 << 6);  // FRN 16: Measured FL
    fspec3 |= (1 << 5);  // FRN 17: Barometric Altitude
    fspec3 |= (1 << 4);  // FRN 18: Geometric Altitude
    fspec3 |= (1 << 3);  // FRN 19: Rate of Climb
    // FX = 0
    record.append(static_cast<char>(fspec3));

    // --- Data items in FRN order ---

    // FRN 1 — I062/010: SAC/SIC — 2 bytes
    record.append(static_cast<char>(data.sac()));
    record.append(static_cast<char>(data.sic()));

    // FRN 3 — I062/070: Time of Track — 3 bytes (LSB = 1/128 s)
    uint32_t timeRaw = static_cast<uint32_t>(data.timestamp() * 128.0);
    record.append(static_cast<char>((timeRaw >> 16) & 0xFF));
    record.append(static_cast<char>((timeRaw >> 8) & 0xFF));
    record.append(static_cast<char>(timeRaw & 0xFF));

    // FRN 4 — I062/105: Position WGS-84 — 8 bytes
    // Latitude: 4 bytes signed, LSB = 180/2^25 degrees
    int32_t latRaw = static_cast<int32_t>(data.latitude() * 33554432.0 / 180.0);
    record.append(static_cast<char>((latRaw >> 24) & 0xFF));
    record.append(static_cast<char>((latRaw >> 16) & 0xFF));
    record.append(static_cast<char>((latRaw >> 8) & 0xFF));
    record.append(static_cast<char>(latRaw & 0xFF));

    // Longitude: 4 bytes signed
    int32_t lonRaw = static_cast<int32_t>(data.longitude() * 33554432.0 / 180.0);
    record.append(static_cast<char>((lonRaw >> 24) & 0xFF));
    record.append(static_cast<char>((lonRaw >> 16) & 0xFF));
    record.append(static_cast<char>((lonRaw >> 8) & 0xFF));
    record.append(static_cast<char>(lonRaw & 0xFF));

    // FRN 5 — I062/100: Position Cartesian — 6 bytes
    // X/Y: 3 bytes signed each, LSB = 0.5 meters
    int32_t xRaw = static_cast<int32_t>(data.positionX() / 0.5);
    record.append(static_cast<char>((xRaw >> 16) & 0xFF));
    record.append(static_cast<char>((xRaw >> 8) & 0xFF));
    record.append(static_cast<char>(xRaw & 0xFF));

    int32_t yRaw = static_cast<int32_t>(data.positionY() / 0.5);
    record.append(static_cast<char>((yRaw >> 16) & 0xFF));
    record.append(static_cast<char>((yRaw >> 8) & 0xFF));
    record.append(static_cast<char>(yRaw & 0xFF));

    // FRN 6 — I062/185: Velocity Cartesian — 4 bytes
    // Vx/Vy: 2 bytes signed each, LSB = 0.25 m/s
    int16_t vxRaw = static_cast<int16_t>(data.velocityX() / 0.25);
    int16_t vyRaw = static_cast<int16_t>(data.velocityY() / 0.25);
    record.append(static_cast<char>((vxRaw >> 8) & 0xFF));
    record.append(static_cast<char>(vxRaw & 0xFF));
    record.append(static_cast<char>((vyRaw >> 8) & 0xFF));
    record.append(static_cast<char>(vyRaw & 0xFF));

    // FRN 7 — I062/210: Acceleration — 2 bytes
    // Ax/Ay: 1 byte signed each, LSB = 0.25 m/s²
    int8_t axRaw = static_cast<int8_t>(data.accelerationX() / 0.25);
    int8_t ayRaw = static_cast<int8_t>(data.accelerationY() / 0.25);
    record.append(static_cast<char>(axRaw));
    record.append(static_cast<char>(ayRaw));

    // FRN 8 — I062/060: Mode 3/A — 2 bytes
    record.append(static_cast<char>((data.mode3A() >> 8) & 0x0F));
    record.append(static_cast<char>(data.mode3A() & 0xFF));

    // FRN 11 — I062/040: Track Number — 2 bytes
    record.append(static_cast<char>((data.trackNumber() >> 8) & 0xFF));
    record.append(static_cast<char>(data.trackNumber() & 0xFF));

    // FRN 16 — I062/136: Measured Flight Level — 2 bytes (LSB = 1/4 FL)
    int16_t mflRaw = static_cast<int16_t>(data.measuredFlightLevel() / 0.25);
    record.append(static_cast<char>((mflRaw >> 8) & 0xFF));
    record.append(static_cast<char>(mflRaw & 0xFF));

    // FRN 17 — I062/130: Barometric Altitude — 2 bytes (LSB = 1/4 FL)
    int16_t baroRaw = static_cast<int16_t>(data.barometricAltitude() / 0.25);
    record.append(static_cast<char>((baroRaw >> 8) & 0xFF));
    record.append(static_cast<char>(baroRaw & 0xFF));

    // FRN 18 — I062/135: Geometric Altitude — 2 bytes (LSB = 6.25 ft)
    int16_t geoRaw = static_cast<int16_t>(data.geometricAltitude() / 6.25);
    record.append(static_cast<char>((geoRaw >> 8) & 0xFF));
    record.append(static_cast<char>(geoRaw & 0xFF));

    // FRN 19 — I062/220: Rate of Climb/Descent — 2 bytes (LSB = 6.25 ft/min)
    int16_t rocRaw = static_cast<int16_t>(data.rateOfClimb() / 6.25);
    record.append(static_cast<char>((rocRaw >> 8) & 0xFF));
    record.append(static_cast<char>(rocRaw & 0xFF));

    // --- Prepend CAT + LEN ---
    QByteArray result;
    uint16_t totalLen = 3 + record.size();
    result.append(static_cast<char>(62));  // CAT = 062
    result.append(static_cast<char>((totalLen >> 8) & 0xFF));
    result.append(static_cast<char>(totalLen & 0xFF));
    result.append(record);

    return result;
}
