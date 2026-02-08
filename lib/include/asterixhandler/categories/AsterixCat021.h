#ifndef ASTERIXCAT021_H
#define ASTERIXCAT021_H

#include "AsterixCatBase.h"

/**
 * @brief ASTERIX Category 021 — ADS-B Target Reports.
 *
 * Transmits ADS-B (Automatic Dependent Surveillance - Broadcast) data
 * including aircraft position, velocity, identification, and flight level.
 *
 * Key Data Items (FRNs):
 *   FRN 1  — I021/010: Data Source Identifier (SAC/SIC) — 2 bytes
 *   FRN 2  — I021/040: Target Report Descriptor — 2+ bytes
 *   FRN 3  — I021/161: Track Number — 2 bytes
 *   FRN 4  — I021/015: Service Identification — 1 byte
 *   FRN 5  — I021/071: Time of Applicability for Position — 3 bytes (LSB = 1/128 s)
 *   FRN 6  — I021/130: Position in WGS-84 — 6 bytes (lat 3 + lon 3)
 *   FRN 7  — I021/131: Position in WGS-84 High Res — 8 bytes
 *
 * Second FSPEC byte:
 *   FRN 8  — I021/072: Time of Applicability for Velocity — 3 bytes
 *   FRN 9  — I021/150: Air Speed — 2 bytes
 *   FRN 10 — I021/151: True Air Speed — 2 bytes
 *   FRN 11 — I021/080: Target Address (24-bit ICAO) — 3 bytes
 *   FRN 12 — I021/073: Time of Message Reception (Position) — 3 bytes
 *   FRN 13 — I021/074: Time of Message Reception (Position, High Prec) — 4 bytes
 *   FRN 14 — I021/075: Time of Message Reception (Velocity) — 3 bytes
 *
 * Third FSPEC byte:
 *   FRN 15 — I021/076: Time of Message Reception (Velocity, High Prec) — 4 bytes
 *   FRN 16 — I021/140: Geometric Height — 2 bytes (LSB = 6.25 ft)
 *   FRN 17 — I021/090: Quality Indicators — 1+ bytes
 *   FRN 18 — I021/210: MOPS Version — 1 byte
 *   FRN 19 — I021/070: Mode 3/A Code — 2 bytes
 *   FRN 20 — I021/230: Roll Angle — 2 bytes
 *   FRN 21 — I021/145: Flight Level — 2 bytes (LSB = 1/4 FL = 25 ft)
 *
 * Fourth FSPEC byte:
 *   FRN 22 — I021/152: Magnetic Heading — 2 bytes (LSB = 360/2^16 deg)
 *   FRN 23 — I021/200: Target Status — 1 byte
 *   FRN 24 — I021/155: Barometric Vertical Rate — 2 bytes
 *   FRN 25 — I021/157: Geometric Vertical Rate — 2 bytes
 *   FRN 26 — I021/160: Airborne Ground Vector — 4 bytes
 *   FRN 27 — I021/165: Track Angle Rate — 2 bytes
 *   FRN 28 — I021/077: Time of Report Transmission — 3 bytes
 */
class AsterixCat021 : public AsterixCatBase
{
public:
    enum FieldId {
        FRN_DATA_SOURCE_ID     = 1,
        FRN_TARGET_DESCRIPTOR  = 2,
        FRN_TRACK_NUMBER       = 3,
        FRN_SERVICE_ID         = 4,
        FRN_TIME_POSITION      = 5,   // I021/071
        FRN_POSITION_WGS84     = 6,   // I021/130
        FRN_POSITION_WGS84_HR  = 7,   // I021/131
        FRN_TIME_VELOCITY      = 8,   // I021/072
        FRN_AIR_SPEED          = 9,   // I021/150
        FRN_TRUE_AIR_SPEED     = 10,  // I021/151
        FRN_TARGET_ADDRESS     = 11,  // I021/080
        FRN_TIME_MSG_RX_POS    = 12,  // I021/073
        FRN_TIME_MSG_RX_POS_HR = 13,  // I021/074
        FRN_TIME_MSG_RX_VEL    = 14,  // I021/075
        FRN_TIME_MSG_RX_VEL_HR = 15,  // I021/076
        FRN_GEOMETRIC_HEIGHT   = 16,  // I021/140
        FRN_QUALITY_INDICATORS = 17,  // I021/090
        FRN_MOPS_VERSION       = 18,  // I021/210
        FRN_MODE3A             = 19,  // I021/070
        FRN_ROLL_ANGLE         = 20,  // I021/230
        FRN_FLIGHT_LEVEL       = 21,  // I021/145
        FRN_MAGNETIC_HEADING   = 22,  // I021/152
        FRN_TARGET_STATUS      = 23,  // I021/200
        FRN_BARO_VERT_RATE     = 24,  // I021/155
        FRN_GEO_VERT_RATE      = 25,  // I021/157
        FRN_GROUND_VECTOR      = 26,  // I021/160
        FRN_TRACK_ANGLE_RATE   = 27,  // I021/165
        FRN_TIME_REPORT_TX     = 28   // I021/077
    };

    AsterixCat021();

    int getCategoryNumber() const override { return 21; }

    static AsterixCat021 parse(const QByteArray& data);

    // --- Field getters ---
    uint32_t getTargetAddress() const { return m_targetAddress; }  // 24-bit ICAO
    double getLatitude() const { return m_latitude; }              // degrees
    double getLongitude() const { return m_longitude; }            // degrees
    double getGroundSpeed() const { return m_groundSpeed; }        // knots
    double getTrackAngle() const { return m_trackAngle; }          // degrees
    double getFlightLevel() const { return m_flightLevel; }        // FL (hundreds of feet)
    double getGeometricHeight() const { return m_geometricHeight; }// feet
    double getMagneticHeading() const { return m_magneticHeading; }// degrees
    uint16_t getTrackNumber() const { return m_trackNumber; }

private:
    uint32_t m_targetAddress = 0;
    double m_latitude = 0.0;
    double m_longitude = 0.0;
    double m_groundSpeed = 0.0;
    double m_trackAngle = 0.0;
    double m_flightLevel = 0.0;
    double m_geometricHeight = 0.0;
    double m_magneticHeading = 0.0;
    uint16_t m_trackNumber = 0;
};

#endif // ASTERIXCAT021_H
