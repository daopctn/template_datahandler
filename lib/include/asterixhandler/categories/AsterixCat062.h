#ifndef ASTERIXCAT062_H
#define ASTERIXCAT062_H

#include "AsterixCatBase.h"
#include <QString>

/**
 * @brief ASTERIX Category 062 — System Track Data.
 *
 * Multi-sensor fused track data produced by tracker systems.
 * Contains high-quality surveillance data with position, velocity,
 * acceleration, identification, and various status information.
 *
 * Key Data Items (FRNs):
 *   FRN 1  — I062/010: Data Source Identifier (SAC/SIC) — 2 bytes
 *   FRN 2  — I062/015: Service Identification — 1 byte
 *   FRN 3  — I062/070: Time of Track Information — 3 bytes (LSB = 1/128 s)
 *   FRN 4  — I062/105: Calculated Track Position (WGS-84) — 8 bytes
 *   FRN 5  — I062/100: Calculated Track Position (Cartesian) — 6 bytes
 *   FRN 6  — I062/185: Calculated Track Velocity (Cartesian) — 4 bytes
 *   FRN 7  — I062/210: Calculated Acceleration (Cartesian) — 2 bytes
 *
 * Second FSPEC byte:
 *   FRN 8  — I062/060: Track Mode 3/A — 2 bytes
 *   FRN 9  — I062/245: Target Identification — 7 bytes
 *   FRN 10 — I062/380: Aircraft Derived Data — compound
 *   FRN 11 — I062/040: Track Number — 2 bytes
 *   FRN 12 — I062/080: Track Status — 1+ bytes (FX)
 *   FRN 13 — I062/290: System Track Update Ages — compound
 *   FRN 14 — I062/200: Mode of Movement — 1 byte
 *
 * Third FSPEC byte:
 *   FRN 15 — I062/295: Track Data Ages — compound
 *   FRN 16 — I062/136: Measured Flight Level — 2 bytes (LSB = 1/4 FL)
 *   FRN 17 — I062/130: Calculated Track Barometric Altitude — 2 bytes
 *   FRN 18 — I062/135: Calculated Track Geometric Altitude — 2 bytes (LSB = 6.25 ft)
 *   FRN 19 — I062/220: Calculated Rate of Climb/Descent — 2 bytes
 *   FRN 20 — I062/390: Flight Plan Related Data — compound
 *   FRN 21 — I062/270: Target Size & Orientation — 1-3 bytes
 */
class AsterixCat062 : public AsterixCatBase
{
public:
    enum FieldId {
        FRN_DATA_SOURCE_ID     = 1,   // I062/010
        FRN_SERVICE_ID         = 2,   // I062/015
        FRN_TIME_OF_TRACK      = 3,   // I062/070
        FRN_POSITION_WGS84     = 4,   // I062/105
        FRN_POSITION_CARTESIAN = 5,   // I062/100
        FRN_VELOCITY_CARTESIAN = 6,   // I062/185
        FRN_ACCELERATION       = 7,   // I062/210
        FRN_MODE3A             = 8,   // I062/060
        FRN_TARGET_ID          = 9,   // I062/245
        FRN_AIRCRAFT_DATA      = 10,  // I062/380
        FRN_TRACK_NUMBER       = 11,  // I062/040
        FRN_TRACK_STATUS       = 12,  // I062/080
        FRN_UPDATE_AGES        = 13,  // I062/290
        FRN_MODE_OF_MOVEMENT   = 14,  // I062/200
        FRN_TRACK_DATA_AGES    = 15,  // I062/295
        FRN_MEASURED_FL        = 16,  // I062/136
        FRN_BARO_ALTITUDE      = 17,  // I062/130
        FRN_GEO_ALTITUDE       = 18,  // I062/135
        FRN_RATE_OF_CLIMB      = 19,  // I062/220
        FRN_FLIGHT_PLAN        = 20,  // I062/390
        FRN_TARGET_SIZE        = 21   // I062/270
    };

    AsterixCat062();

    int getCategoryNumber() const override { return 62; }

    static AsterixCat062 parse(const QByteArray& data);

    // --- Field getters ---

    // Position (WGS-84)
    double getLatitude() const { return m_latitude; }       // degrees
    double getLongitude() const { return m_longitude; }      // degrees

    // Position (Cartesian)
    double getPositionX() const { return m_posX; }           // meters (or 0.5 m LSB)
    double getPositionY() const { return m_posY; }           // meters

    // Velocity
    double getVelocityX() const { return m_velX; }           // m/s
    double getVelocityY() const { return m_velY; }           // m/s

    // Acceleration
    double getAccelerationX() const { return m_accX; }       // m/s²
    double getAccelerationY() const { return m_accY; }       // m/s²

    // Track info
    uint16_t getTrackNumber() const { return m_trackNumber; }
    uint16_t getMode3A() const { return m_mode3A; }
    QString getCallsign() const { return m_callsign; }

    // Altitude
    double getMeasuredFlightLevel() const { return m_measuredFL; }    // FL
    double getBarometricAltitude() const { return m_baroAltitude; }   // FL
    double getGeometricAltitude() const { return m_geoAltitude; }     // feet
    double getRateOfClimb() const { return m_rateOfClimb; }           // ft/min

private:
    double m_latitude = 0.0;
    double m_longitude = 0.0;
    double m_posX = 0.0;
    double m_posY = 0.0;
    double m_velX = 0.0;
    double m_velY = 0.0;
    double m_accX = 0.0;
    double m_accY = 0.0;
    uint16_t m_trackNumber = 0;
    uint16_t m_mode3A = 0;
    QString m_callsign;
    double m_measuredFL = 0.0;
    double m_baroAltitude = 0.0;
    double m_geoAltitude = 0.0;
    double m_rateOfClimb = 0.0;
};

#endif // ASTERIXCAT062_H
