#ifndef ASTERIXHANDLERS_H
#define ASTERIXHANDLERS_H

/**
 * @brief Type aliases for all handler configurations.
 *
 * Each alias combines:
 *   - Domain data type (SignalProcessing, FlightData, RadarData, TrackData)
 *   - ASTERIX category unpacker (GenericAsterixUnpacker<AsterixCatXXX>)
 *   - Converter (XxxCatYyyConverter)
 *
 * Usage:
 *   ThreadSafeQueue<RadarData> queue;
 *   RadarDataCat48Handler handler(&queue);
 *   handler.feedData(rawBytes);
 */

// Core templates
#include <asterixhandler/core/GenericDataHandler.h>
#include <asterixhandler/core/GenericAsterixUnpacker.h>
#include <asterixhandler/core/ThreadSafeQueue.h>

// Categories
#include <asterixhandler/categories/AsterixCat002.h>
#include <asterixhandler/categories/AsterixCat008.h>
#include <asterixhandler/categories/AsterixCat010.h>
#include <asterixhandler/categories/AsterixCat021.h>
#include <asterixhandler/categories/AsterixCat048.h>
#include <asterixhandler/categories/AsterixCat062.h>

// Data types
#include <asterixhandler/datatypes/SignalProcessing.h>
#include <asterixhandler/datatypes/FlightData.h>
#include <asterixhandler/datatypes/RadarData.h>
#include <asterixhandler/datatypes/TrackData.h>

// Converters
#include <asterixhandler/converters/SignalProcessingCat2Converter.h>
#include <asterixhandler/converters/SignalProcessingCat8Converter.h>
#include <asterixhandler/converters/SignalProcessingCat10Converter.h>
#include <asterixhandler/converters/FlightDataCat21Converter.h>
#include <asterixhandler/converters/RadarDataCat48Converter.h>
#include <asterixhandler/converters/TrackDataCat62Converter.h>

// ============================================================================
// Signal Processing handlers (CAT 002, 008, 010)
// ============================================================================

/** Handler for CAT 002 (Service Messages) → SignalProcessing */
using SignalProcessingCat2Handler = GenericDataHandler<
    SignalProcessing,
    GenericAsterixUnpacker<AsterixCat002>,
    SignalProcessingCat2Converter
>;

/** Handler for CAT 008 (Weather Data) → SignalProcessing */
using SignalProcessingCat8Handler = GenericDataHandler<
    SignalProcessing,
    GenericAsterixUnpacker<AsterixCat008>,
    SignalProcessingCat8Converter
>;

/** Handler for CAT 010 (SMR/Surface Movement) → SignalProcessing */
using SignalProcessingCat10Handler = GenericDataHandler<
    SignalProcessing,
    GenericAsterixUnpacker<AsterixCat010>,
    SignalProcessingCat10Converter
>;

// ============================================================================
// Flight Data handler (CAT 021)
// ============================================================================

/** Handler for CAT 021 (ADS-B Target Reports) → FlightData */
using FlightDataCat21Handler = GenericDataHandler<
    FlightData,
    GenericAsterixUnpacker<AsterixCat021>,
    FlightDataCat21Converter
>;

// ============================================================================
// Radar Data handler (CAT 048)
// ============================================================================

/** Handler for CAT 048 (Monoradar Target Reports) → RadarData */
using RadarDataCat48Handler = GenericDataHandler<
    RadarData,
    GenericAsterixUnpacker<AsterixCat048>,
    RadarDataCat48Converter
>;

// ============================================================================
// Track Data handler (CAT 062)
// ============================================================================

/** Handler for CAT 062 (System Track Data) → TrackData */
using TrackDataCat62Handler = GenericDataHandler<
    TrackData,
    GenericAsterixUnpacker<AsterixCat062>,
    TrackDataCat62Converter
>;

#endif // ASTERIXHANDLERS_H
