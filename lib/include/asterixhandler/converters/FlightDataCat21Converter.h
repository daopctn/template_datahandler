#ifndef FLIGHTDATACAT21CONVERTER_H
#define FLIGHTDATACAT21CONVERTER_H

#include "../core/IAsterixConverter.h"
#include "../datatypes/FlightData.h"
#include "../categories/AsterixCat021.h"

/**
 * @brief Converter between AsterixCat021 (ADS-B Target Reports) and FlightData.
 *
 * Mapping:
 *   - SAC/SIC → (not stored in FlightData — ADS-B is typically single-source)
 *   - Target Address (24-bit ICAO) → targetAddress
 *   - Position WGS-84 (lat/lon) → position
 *   - Ground Vector (speed + track angle) → velocity
 *   - Flight Level → flightLevel
 *   - Geometric Height → geometricHeight
 *   - Time of Applicability → timestamp
 *   - Track Number → trackNumber
 */
class FlightDataCat21Converter : public IAsterixConverter<FlightData, AsterixCat021>
{
public:
    FlightData convert(const AsterixCat021& cat) const override;
    QByteArray encode(const FlightData& data) const override;
};

#endif // FLIGHTDATACAT21CONVERTER_H
