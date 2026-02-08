#ifndef ASTERIXCAT008_H
#define ASTERIXCAT008_H

#include "AsterixCatBase.h"

/**
 * @brief ASTERIX Category 008 — Monoradar Derived Weather Information.
 *
 * Transmits weather/precipitation data from weather radar processors.
 *
 * Key Data Items (FRNs):
 *   FRN 1 — I008/010: Data Source Identifier (SAC/SIC) — 2 bytes
 *   FRN 2 — I008/000: Message Type — 1 byte
 *   FRN 3 — I008/020: Vector Qualifier — 1+ bytes (FX extensible)
 *   FRN 4 — I008/036: Sequence of Contour Points (Cartesian) — variable
 *   FRN 5 — I008/034: Sequence of Polar Vectors — variable
 *   FRN 6 — I008/040: Contour Identifier — 2 bytes
 *   FRN 7 — I008/050: Sequence of Contour Points (Polar) — variable
 */
class AsterixCat008 : public AsterixCatBase
{
public:
    enum FieldId {
        FRN_DATA_SOURCE_ID    = 1,  // I008/010
        FRN_MESSAGE_TYPE      = 2,  // I008/000
        FRN_VECTOR_QUALIFIER  = 3,  // I008/020
        FRN_CONTOUR_CARTESIAN = 4,  // I008/036
        FRN_POLAR_VECTORS     = 5,  // I008/034
        FRN_CONTOUR_ID        = 6,  // I008/040
        FRN_CONTOUR_POLAR     = 7   // I008/050
    };

    // Message Types
    enum MessageType : uint8_t {
        PolarVector   = 1,
        CartesianVector = 2,
        ContourRecord = 3,
        PolarContour  = 4
    };

    // Weather intensity levels
    enum Intensity : uint8_t {
        Light    = 0,
        Moderate = 1,
        Heavy    = 2,
        VeryHeavy = 3
    };

    AsterixCat008();

    int getCategoryNumber() const override { return 8; }

    static AsterixCat008 parse(const QByteArray& data);

    // --- Field getters ---
    uint8_t getMessageType() const { return m_messageType; }
    Intensity getIntensity() const { return m_intensity; }
    uint16_t getContourId() const { return m_contourId; }

    // Weather-specific data
    double getStartRange() const { return m_startRange; }     // nautical miles
    double getEndRange() const { return m_endRange; }         // nautical miles
    double getAzimuth() const { return m_azimuth; }           // degrees

private:
    uint8_t m_messageType = 0;
    Intensity m_intensity = Light;
    uint16_t m_contourId = 0;
    double m_startRange = 0.0;
    double m_endRange = 0.0;
    double m_azimuth = 0.0;
};

#endif // ASTERIXCAT008_H
