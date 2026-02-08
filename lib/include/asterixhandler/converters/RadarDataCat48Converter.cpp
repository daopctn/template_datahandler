#include "RadarDataCat48Converter.h"

RadarData RadarDataCat48Converter::convert(const AsterixCat048& cat) const
{
    RadarData rd;

    // SAC/SIC — radar sensor identification
    rd.setSensorId(cat.getSac(), cat.getSic());

    // Timestamp — seconds since midnight UTC
    rd.setTimestamp(cat.getTimeOfDay());

    // Measured position in polar coordinates (rho in NM, theta in degrees)
    rd.setPolarPosition(cat.getRho(), cat.getTheta());

    // Calculated position in Cartesian (NM)
    rd.setCartesianPosition(cat.getPositionX(), cat.getPositionY());

    // Mode 3/A squawk code (octal)
    rd.setMode3A(cat.getMode3A());

    // Flight Level from Mode C (FL units)
    rd.setFlightLevel(cat.getFlightLevel());

    // Track velocity — ground speed (knots) and heading (degrees)
    rd.setTrackVelocity(cat.getGroundSpeed(), cat.getHeading());

    // Aircraft address — 24-bit ICAO code
    rd.setAircraftAddress(cat.getAircraftAddress());

    // Track number
    rd.setTrackNumber(cat.getTrackNumber());

    return rd;
}

QByteArray RadarDataCat48Converter::encode(const RadarData& data) const
{
    QByteArray record;

    // --- FSPEC ---
    // Byte 1 (FRN 1-7): FRN1=SAC/SIC, FRN2=Time, FRN3=Descriptor, FRN4=PosPolar,
    //                    FRN5=Mode3A, FRN6=FlightLevel
    // Byte 2 (FRN 8-14): FRN8=AircraftAddr, FRN11=TrackNum, FRN12=PosCart, FRN13=Velocity

    uint8_t fspec1 = 0;
    fspec1 |= (1 << 7);  // FRN 1: Data Source ID
    fspec1 |= (1 << 6);  // FRN 2: Time of Day
    fspec1 |= (1 << 5);  // FRN 3: Target Report Descriptor
    fspec1 |= (1 << 4);  // FRN 4: Measured Position (Polar)
    fspec1 |= (1 << 3);  // FRN 5: Mode 3/A
    fspec1 |= (1 << 2);  // FRN 6: Flight Level
    // FRN 7 = 0 (no radar plot characteristics)
    fspec1 |= 0x01;      // FX = 1 (extension follows)
    record.append(static_cast<char>(fspec1));

    uint8_t fspec2 = 0;
    if (data.aircraftAddress() != 0) {
        fspec2 |= (1 << 7);  // FRN 8: Aircraft Address
    }
    // FRN 9, 10 = 0
    fspec2 |= (1 << 4);  // FRN 11: Track Number
    fspec2 |= (1 << 3);  // FRN 12: Calculated Position (Cartesian)
    fspec2 |= (1 << 2);  // FRN 13: Track Velocity
    // FX = 0
    record.append(static_cast<char>(fspec2));

    // --- Data items in FRN order ---

    // FRN 1 — I048/010: SAC/SIC — 2 bytes
    record.append(static_cast<char>(data.sac()));
    record.append(static_cast<char>(data.sic()));

    // FRN 2 — I048/140: Time of Day — 3 bytes (LSB = 1/128 s)
    uint32_t timeRaw = static_cast<uint32_t>(data.timestamp() * 128.0);
    record.append(static_cast<char>((timeRaw >> 16) & 0xFF));
    record.append(static_cast<char>((timeRaw >> 8) & 0xFF));
    record.append(static_cast<char>(timeRaw & 0xFF));

    // FRN 3 — I048/020: Target Report Descriptor — 1 byte (minimal: TYP=0, FX=0)
    record.append(static_cast<char>(0x00));

    // FRN 4 — I048/040: Measured Position (Polar) — 4 bytes
    // Rho: 2 bytes unsigned, LSB = 1/256 NM
    uint16_t rhoRaw = static_cast<uint16_t>(data.rho() * 256.0);
    record.append(static_cast<char>((rhoRaw >> 8) & 0xFF));
    record.append(static_cast<char>(rhoRaw & 0xFF));
    // Theta: 2 bytes unsigned, LSB = 360/65536 degrees
    uint16_t thetaRaw = static_cast<uint16_t>(data.theta() * 65536.0 / 360.0);
    record.append(static_cast<char>((thetaRaw >> 8) & 0xFF));
    record.append(static_cast<char>(thetaRaw & 0xFF));

    // FRN 5 — I048/070: Mode 3/A — 2 bytes (bits 11-0)
    record.append(static_cast<char>((data.mode3A() >> 8) & 0x0F));
    record.append(static_cast<char>(data.mode3A() & 0xFF));

    // FRN 6 — I048/090: Flight Level — 2 bytes (LSB = 1/4 FL)
    int16_t flRaw = static_cast<int16_t>(data.flightLevel() / 0.25);
    record.append(static_cast<char>((flRaw >> 8) & 0xFF));
    record.append(static_cast<char>(flRaw & 0xFF));

    // FRN 8 — I048/220: Aircraft Address — 3 bytes (if present)
    if (data.aircraftAddress() != 0) {
        record.append(static_cast<char>((data.aircraftAddress() >> 16) & 0xFF));
        record.append(static_cast<char>((data.aircraftAddress() >> 8) & 0xFF));
        record.append(static_cast<char>(data.aircraftAddress() & 0xFF));
    }

    // FRN 11 — I048/161: Track Number — 2 bytes
    record.append(static_cast<char>((data.trackNumber() >> 8) & 0x0F));
    record.append(static_cast<char>(data.trackNumber() & 0xFF));

    // FRN 12 — I048/042: Calculated Position (Cartesian) — 4 bytes
    // X/Y: 2 bytes signed each, LSB = 1/128 NM
    int16_t xRaw = static_cast<int16_t>(data.positionX() * 128.0);
    int16_t yRaw = static_cast<int16_t>(data.positionY() * 128.0);
    record.append(static_cast<char>((xRaw >> 8) & 0xFF));
    record.append(static_cast<char>(xRaw & 0xFF));
    record.append(static_cast<char>((yRaw >> 8) & 0xFF));
    record.append(static_cast<char>(yRaw & 0xFF));

    // FRN 13 — I048/200: Track Velocity — 4 bytes
    // Ground Speed: 2 bytes unsigned, LSB = 2^-14 NM/s
    uint16_t gsRaw = static_cast<uint16_t>(data.groundSpeed() * 16384.0 / 3600.0);
    record.append(static_cast<char>((gsRaw >> 8) & 0xFF));
    record.append(static_cast<char>(gsRaw & 0xFF));
    // Heading: 2 bytes unsigned, LSB = 360/65536 degrees
    uint16_t hdgRaw = static_cast<uint16_t>(data.heading() * 65536.0 / 360.0);
    record.append(static_cast<char>((hdgRaw >> 8) & 0xFF));
    record.append(static_cast<char>(hdgRaw & 0xFF));

    // --- Prepend CAT + LEN ---
    QByteArray result;
    uint16_t totalLen = 3 + record.size();
    result.append(static_cast<char>(48));  // CAT = 048
    result.append(static_cast<char>((totalLen >> 8) & 0xFF));
    result.append(static_cast<char>(totalLen & 0xFF));
    result.append(record);

    return result;
}
