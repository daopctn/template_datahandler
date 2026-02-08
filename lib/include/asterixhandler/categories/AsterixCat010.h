#ifndef ASTERIXCAT010_H
#define ASTERIXCAT010_H

#include "AsterixCatBase.h"

/**
 * @brief ASTERIX Category 010 — Transmission of Monosensor Surface Movement Data.
 *
 * Used by SMR (Surface Movement Radar) and MLAT systems.
 * Uses Cartesian coordinates (X/Y in meters) rather than WGS-84 lat/lon.
 *
 * Key Data Items (FRNs):
 *   FRN 1 — I010/010: Data Source Identifier (SAC/SIC) — 2 bytes
 *   FRN 2 — I010/000: Message Type — 1 byte
 *   FRN 3 — I010/020: Target Report Descriptor — 1+ bytes (FX)
 *   FRN 4 — I010/140: Time of Day — 3 bytes (LSB = 1/128 s)
 *   FRN 5 — I010/041: Position in WGS-84 — 8 bytes (lat/lon)
 *   FRN 6 — I010/040: Measured Position in Polar — 4 bytes (rho/theta)
 *   FRN 7 — I010/042: Position in Cartesian — 4 bytes (X/Y)
 *
 * Second FSPEC byte:
 *   FRN 8  — I010/200: Calculated Track Velocity (Polar) — 4 bytes
 *   FRN 9  — I010/202: Calculated Track Velocity (Cartesian) — 4 bytes
 *   FRN 10 — I010/161: Track Number — 2 bytes
 *   FRN 11 — I010/170: Track Status — 1+ bytes (FX)
 *   FRN 12 — I010/060: Mode-3/A Code — 2 bytes
 *   FRN 13 — I010/220: Target Address (ICAO) — 3 bytes
 *   FRN 14 — I010/245: Target Identification — 7 bytes
 */
class AsterixCat010 : public AsterixCatBase
{
public:
    enum FieldId {
        FRN_DATA_SOURCE_ID      = 1,   // I010/010
        FRN_MESSAGE_TYPE        = 2,   // I010/000
        FRN_TARGET_DESCRIPTOR   = 3,   // I010/020
        FRN_TIME_OF_DAY         = 4,   // I010/140
        FRN_POSITION_WGS84      = 5,   // I010/041
        FRN_POSITION_POLAR      = 6,   // I010/040
        FRN_POSITION_CARTESIAN  = 7,   // I010/042
        FRN_VELOCITY_POLAR      = 8,   // I010/200
        FRN_VELOCITY_CARTESIAN  = 9,   // I010/202
        FRN_TRACK_NUMBER        = 10,  // I010/161
        FRN_TRACK_STATUS        = 11,  // I010/170
        FRN_MODE3A              = 12,  // I010/060
        FRN_TARGET_ADDRESS      = 13,  // I010/220
        FRN_TARGET_ID           = 14   // I010/245
    };

    enum MessageType : uint8_t {
        TargetReport     = 1,
        StartOfUpdate    = 2,
        PeriodicStatus   = 3,
        EventStatus      = 4
    };

    // Detection modes from Target Report Descriptor
    enum DetectionMode : uint8_t {
        PSR    = 0,  // Primary Surveillance Radar
        SSR    = 1,  // Secondary Surveillance Radar
        Combined = 2,
        MLAT   = 3   // Multilateration
    };

    AsterixCat010();

    int getCategoryNumber() const override { return 10; }

    static AsterixCat010 parse(const QByteArray& data);

    // --- Field getters ---
    uint8_t getMessageType() const { return m_messageType; }
    DetectionMode getDetectionMode() const { return m_detectionMode; }

    // Cartesian position (meters)
    double getPositionX() const { return m_posX; }
    double getPositionY() const { return m_posY; }

    // Target size
    double getTargetLength() const { return m_targetLength; }
    double getTargetWidth() const { return m_targetWidth; }

    // Track info
    uint16_t getTrackNumber() const { return m_trackNumber; }

    // Velocity (m/s)
    double getVelocityX() const { return m_velX; }
    double getVelocityY() const { return m_velY; }

private:
    uint8_t m_messageType = 0;
    DetectionMode m_detectionMode = PSR;
    double m_posX = 0.0;            // meters
    double m_posY = 0.0;            // meters
    double m_targetLength = 0.0;    // meters
    double m_targetWidth = 0.0;     // meters
    uint16_t m_trackNumber = 0;
    double m_velX = 0.0;            // m/s
    double m_velY = 0.0;            // m/s
};

#endif // ASTERIXCAT010_H
