#ifndef ASTERIXCAT048_H
#define ASTERIXCAT048_H

#include "AsterixCatBase.h"

/**
 * @brief ASTERIX Category 048 — Monoradar Target Reports.
 *
 * Primary radar surveillance data including plot/track data.
 *
 * Key Data Items (FRNs):
 *   FRN 1  — I048/010: Data Source Identifier (SAC/SIC) — 2 bytes
 *   FRN 2  — I048/140: Time of Day — 3 bytes (LSB = 1/128 s)
 *   FRN 3  — I048/020: Target Report Descriptor — 1+ bytes (FX)
 *   FRN 4  — I048/040: Measured Position in Polar — 4 bytes (rho/theta)
 *   FRN 5  — I048/070: Mode 3/A Code in Octal — 2 bytes
 *   FRN 6  — I048/090: Flight Level (Mode C) — 2 bytes (LSB = 1/4 FL)
 *   FRN 7  — I048/130: Radar Plot Characteristics — variable (1+N bytes)
 *
 * Second FSPEC byte:
 *   FRN 8  — I048/220: Aircraft Address (ICAO 24-bit) — 3 bytes
 *   FRN 9  — I048/240: Aircraft Identification (callsign) — 6 bytes
 *   FRN 10 — I048/250: Mode S MB Data — variable (1+N*8 bytes)
 *   FRN 11 — I048/161: Track Number — 2 bytes
 *   FRN 12 — I048/042: Calculated Position in Cartesian — 4 bytes (X/Y)
 *   FRN 13 — I048/200: Calculated Track Velocity (Polar) — 4 bytes
 *   FRN 14 — I048/170: Track Status — 1+ bytes (FX)
 */
class AsterixCat048 : public AsterixCatBase
{
public:
    enum FieldId {
        FRN_DATA_SOURCE_ID    = 1,   // I048/010
        FRN_TIME_OF_DAY       = 2,   // I048/140
        FRN_TARGET_DESCRIPTOR = 3,   // I048/020
        FRN_POSITION_POLAR    = 4,   // I048/040
        FRN_MODE3A            = 5,   // I048/070
        FRN_FLIGHT_LEVEL      = 6,   // I048/090
        FRN_PLOT_CHARS        = 7,   // I048/130
        FRN_AIRCRAFT_ADDRESS  = 8,   // I048/220
        FRN_AIRCRAFT_ID       = 9,   // I048/240
        FRN_MODE_S_MB         = 10,  // I048/250
        FRN_TRACK_NUMBER      = 11,  // I048/161
        FRN_POSITION_CART     = 12,  // I048/042
        FRN_TRACK_VELOCITY    = 13,  // I048/200
        FRN_TRACK_STATUS      = 14   // I048/170
    };

    AsterixCat048();

    int getCategoryNumber() const override { return 48; }

    static AsterixCat048 parse(const QByteArray& data);

    // --- Field getters ---

    // Measured position (polar)
    double getRho() const { return m_rho; }           // nautical miles
    double getTheta() const { return m_theta; }       // degrees

    // Calculated position (Cartesian)
    double getPositionX() const { return m_posX; }    // nautical miles
    double getPositionY() const { return m_posY; }    // nautical miles

    // Mode 3/A code (octal squawk)
    uint16_t getMode3A() const { return m_mode3A; }

    // Flight level
    double getFlightLevel() const { return m_flightLevel; }  // FL units

    // Track velocity
    double getGroundSpeed() const { return m_groundSpeed; }   // knots
    double getHeading() const { return m_heading; }           // degrees

    // Aircraft info
    uint32_t getAircraftAddress() const { return m_aircraftAddress; }  // 24-bit ICAO
    uint16_t getTrackNumber() const { return m_trackNumber; }

private:
    double m_rho = 0.0;
    double m_theta = 0.0;
    double m_posX = 0.0;
    double m_posY = 0.0;
    uint16_t m_mode3A = 0;
    double m_flightLevel = 0.0;
    double m_groundSpeed = 0.0;
    double m_heading = 0.0;
    uint32_t m_aircraftAddress = 0;
    uint16_t m_trackNumber = 0;
};

#endif // ASTERIXCAT048_H
