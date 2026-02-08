#ifndef TRACKDATACAT62CONVERTER_H
#define TRACKDATACAT62CONVERTER_H

#include "../core/IAsterixConverter.h"
#include "../datatypes/TrackData.h"
#include "../categories/AsterixCat062.h"

/**
 * @brief Converter between AsterixCat062 (System Track Data) and TrackData.
 *
 * CAT 062 is the most feature-rich category, providing fused multi-sensor
 * track data with position, velocity, acceleration, identification, and altitude.
 *
 * Mapping:
 *   - SAC/SIC → sensorId
 *   - Time of Track → timestamp
 *   - Position WGS-84 → positionWGS84
 *   - Position Cartesian → positionCartesian
 *   - Velocity Cartesian → velocity
 *   - Acceleration → acceleration
 *   - Track Number → trackNumber
 *   - Mode 3/A → mode3A
 *   - Target Identification → callsign
 *   - Measured FL / Baro Alt / Geo Alt → altitude fields
 *   - Rate of Climb → rateOfClimb
 */
class TrackDataCat62Converter : public IAsterixConverter<TrackData, AsterixCat062>
{
public:
    TrackData convert(const AsterixCat062& cat) const override;
    QByteArray encode(const TrackData& data) const override;
};

#endif // TRACKDATACAT62CONVERTER_H
