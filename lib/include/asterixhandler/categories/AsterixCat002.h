#ifndef ASTERIXCAT002_H
#define ASTERIXCAT002_H

#include "AsterixCatBase.h"

/**
 * @brief ASTERIX Category 002 — Service Messages.
 *
 * Used by radar sensors to transmit service/status information.
 *
 * Key Data Items (FRNs):
 *   FRN 1 — I002/010: Data Source Identifier (SAC/SIC) — 2 bytes
 *   FRN 2 — I002/000: Message Type — 1 byte
 *   FRN 3 — I002/020: Sector Number — 1 byte (LSB = 360°/256 ≈ 1.40625°)
 *   FRN 4 — I002/030: Time of Day — 3 bytes (LSB = 1/128 s)
 *   FRN 5 — I002/041: Antenna Rotation Speed — 2 bytes (LSB = 1/128 s per revolution)
 *   FRN 6 — I002/050: Station Configuration Status — variable
 *   FRN 7 — I002/060: Station Processing Mode — variable
 */
class AsterixCat002 : public AsterixCatBase
{
public:
    // Field Reference Numbers
    enum FieldId {
        FRN_DATA_SOURCE_ID  = 1,  // I002/010
        FRN_MESSAGE_TYPE    = 2,  // I002/000
        FRN_SECTOR_NUMBER   = 3,  // I002/020
        FRN_TIME_OF_DAY     = 4,  // I002/030
        FRN_ANTENNA_SPEED   = 5,  // I002/041
        FRN_STATION_CONFIG  = 6,  // I002/050
        FRN_PROCESSING_MODE = 7   // I002/060
    };

    // Message types
    enum MessageType : uint8_t {
        NorthMarker     = 1,
        SectorCrossing  = 2,
        SouthMarker     = 3,
        ActivationMsg   = 8
    };

    AsterixCat002();

    int getCategoryNumber() const override { return 2; }

    /**
     * @brief Parse raw record data into an AsterixCat002 object.
     * @param data  Record data (after CAT+LEN, starting with FSPEC)
     * @return Parsed object
     */
    static AsterixCat002 parse(const QByteArray& data);

    // --- Field getters ---
    uint8_t getMessageType() const { return m_messageType; }
    double getSectorNumber() const { return m_sectorNumber; }    // degrees (0-360)
    double getAntennaSpeed() const { return m_antennaSpeed; }    // seconds per revolution

private:
    uint8_t m_messageType = 0;
    double m_sectorNumber = 0.0;   // degrees
    double m_antennaSpeed = 0.0;   // seconds per revolution
};

#endif // ASTERIXCAT002_H
