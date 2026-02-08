#ifndef RADARDATACAT48CONVERTER_H
#define RADARDATACAT48CONVERTER_H

#include "../core/IAsterixConverter.h"
#include "../datatypes/RadarData.h"
#include "../categories/AsterixCat048.h"

/**
 * @brief Converter between AsterixCat048 (Monoradar Target Reports) and RadarData.
 *
 * Mapping:
 *   - SAC/SIC → sensorId
 *   - Time of Day → timestamp
 *   - Measured Position (rho/theta) → polarPosition
 *   - Calculated Position (X/Y NM) → cartesianPosition
 *   - Mode 3/A Code → mode3A
 *   - Flight Level (Mode C) → flightLevel
 *   - Calculated Track Velocity → trackVelocity
 *   - Aircraft Address (ICAO) → aircraftAddress
 *   - Track Number → trackNumber
 */
class RadarDataCat48Converter : public IAsterixConverter<RadarData, AsterixCat048>
{
public:
    RadarData convert(const AsterixCat048& cat) const override;
    QByteArray encode(const RadarData& data) const override;
};

#endif // RADARDATACAT48CONVERTER_H
