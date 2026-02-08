#include "AsterixHandlers.h"

#include <QCoreApplication>
#include <QDebug>
#include <QThread>
#include <thread>
#include <atomic>
#include <chrono>

// ============================================================================
// Helper: Build simulated ASTERIX data blocks for testing
// ============================================================================

/**
 * Build a simulated CAT 002 ASTERIX data block (Service Message).
 * Uses the encoder from SignalProcessingCat2Converter for correctness.
 */
static QByteArray buildSimulatedCat002()
{
    SignalProcessing sp;
    sp.setSensorId(1, 10);           // SAC=1, SIC=10
    sp.setMessageType(2);            // Sector Crossing
    sp.setSectorNumber(45.0);        // 45 degrees
    sp.setTimeOfDay(43200.0);        // 12:00:00 UTC (noon)
    sp.setAntennaSpeed(4.0);         // 4 seconds per revolution

    SignalProcessingCat2Converter converter;
    return converter.encode(sp);
}

/**
 * Build a simulated CAT 008 ASTERIX data block (Weather).
 */
static QByteArray buildSimulatedCat008()
{
    SignalProcessing sp;
    sp.setSensorId(1, 20);
    sp.setMessageType(1);            // Polar Vector
    sp.setDetectionMode(2);          // Heavy weather
    sp.setTargetPosition(5.0, 15.0); // Range 5-15 NM
    sp.setSectorNumber(120.0);       // Azimuth 120 degrees
    sp.setTimeOfDay(43210.0);

    SignalProcessingCat8Converter converter;
    return converter.encode(sp);
}

/**
 * Build a simulated CAT 048 ASTERIX data block (Radar Target).
 */
static QByteArray buildSimulatedCat048()
{
    RadarData rd;
    rd.setSensorId(2, 30);
    rd.setTimestamp(43200.5);
    rd.setPolarPosition(50.0, 135.0);      // 50 NM, 135 degrees
    rd.setCartesianPosition(35.36, 35.36); // ~50 NM at 45 deg
    rd.setMode3A(0x1234);                   // Squawk 1234
    rd.setFlightLevel(350.0);               // FL 350
    rd.setTrackVelocity(450.0, 270.0);      // 450 kts heading 270
    rd.setAircraftAddress(0xABCDEF);         // ICAO address
    rd.setTrackNumber(42);

    RadarDataCat48Converter converter;
    return converter.encode(rd);
}

/**
 * Build a simulated CAT 062 ASTERIX data block (System Track).
 */
static QByteArray buildSimulatedCat062()
{
    TrackData td;
    td.setSensorId(3, 40);
    td.setTimestamp(43201.0);
    td.setPositionWGS84(51.4700, -0.4543);   // Near London Heathrow
    td.setPositionCartesian(1000.0, 2000.0);
    td.setVelocity(200.0, -50.0);             // m/s
    td.setAcceleration(0.5, -0.25);            // m/s²
    td.setTrackNumber(100);
    td.setMode3A(0x7700);                      // Emergency squawk
    td.setMeasuredFlightLevel(350.0);
    td.setBarometricAltitude(350.0);
    td.setGeometricAltitude(35000.0);
    td.setRateOfClimb(0.0);

    TrackDataCat62Converter converter;
    return converter.encode(td);
}

// ============================================================================
// Consumer thread function
// ============================================================================

template <typename TData>
void consumerThread(const QString& name,
                    ThreadSafeQueue<TData>* queue,
                    std::atomic<bool>* running,
                    void (*printFunc)(const QString&, const TData&))
{
    qDebug().noquote() << QString("[%1] Consumer started").arg(name);

    while (running->load()) {
        TData item;
        if (queue->pop(item, 500)) {  // 500ms timeout
            printFunc(name, item);
        }
    }

    // Drain remaining items
    TData item;
    while (queue->pop(item, 100)) {
        printFunc(name, item);
    }

    qDebug().noquote() << QString("[%1] Consumer stopped").arg(name);
}

// ============================================================================
// Print functions for each data type
// ============================================================================

static void printSignalProcessing(const QString& name, const SignalProcessing& sp)
{
    qDebug().noquote() << QString("[%1] SignalProcessing: SAC=%2 SIC=%3 MsgType=%4 "
                                  "Sector=%5° Time=%6s AntennaSpeed=%7s "
                                  "Pos=(%8, %9) DetMode=%10")
        .arg(name)
        .arg(sp.sac())
        .arg(sp.sic())
        .arg(sp.messageType())
        .arg(sp.sectorNumber(), 0, 'f', 1)
        .arg(sp.timeOfDay(), 0, 'f', 3)
        .arg(sp.antennaSpeed(), 0, 'f', 3)
        .arg(sp.positionX(), 0, 'f', 1)
        .arg(sp.positionY(), 0, 'f', 1)
        .arg(sp.detectionMode());
}

static void printRadarData(const QString& name, const RadarData& rd)
{
    qDebug().noquote() << QString("[%1] RadarData: SAC=%2 SIC=%3 "
                                  "Rho=%4NM Theta=%5° FL=%6 "
                                  "GS=%7kts Hdg=%8° ICAO=%9 Track#%10")
        .arg(name)
        .arg(rd.sac())
        .arg(rd.sic())
        .arg(rd.rho(), 0, 'f', 2)
        .arg(rd.theta(), 0, 'f', 1)
        .arg(rd.flightLevel(), 0, 'f', 1)
        .arg(rd.groundSpeed(), 0, 'f', 1)
        .arg(rd.heading(), 0, 'f', 1)
        .arg(rd.aircraftAddress(), 6, 16, QChar('0'))
        .arg(rd.trackNumber());
}

static void printTrackData(const QString& name, const TrackData& td)
{
    qDebug().noquote() << QString("[%1] TrackData: SAC=%2 SIC=%3 "
                                  "Lat=%4 Lon=%5 Vx=%6m/s Vy=%7m/s "
                                  "FL=%8 GeoAlt=%9ft Track#%10")
        .arg(name)
        .arg(td.sac())
        .arg(td.sic())
        .arg(td.latitude(), 0, 'f', 4)
        .arg(td.longitude(), 0, 'f', 4)
        .arg(td.velocityX(), 0, 'f', 1)
        .arg(td.velocityY(), 0, 'f', 1)
        .arg(td.measuredFlightLevel(), 0, 'f', 1)
        .arg(td.geometricAltitude(), 0, 'f', 0)
        .arg(td.trackNumber());
}

// ============================================================================
// Main application
// ============================================================================

int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);

    qDebug() << "=== ASTERIX Data Handler - Multi-Device Example ===\n";

    // ---- Step 1: Create shared queues for each data type ----
    // Multiple devices of the same type push into the same queue.
    ThreadSafeQueue<SignalProcessing> signalQueue(1000);  // Bounded to 1000 items
    ThreadSafeQueue<RadarData> radarQueue(1000);
    ThreadSafeQueue<TrackData> trackQueue(1000);

    qDebug() << "Queues created: SignalProcessing, RadarData, TrackData";

    // ---- Step 2: Create handlers for each device ----
    // Device 1: CAT 002 → SignalProcessing
    SignalProcessingCat2Handler device1_cat002(&signalQueue);

    // Device 2: CAT 008 → SignalProcessing (same queue as Device 1!)
    SignalProcessingCat8Handler device2_cat008(&signalQueue);

    // Device 3: CAT 048 → RadarData
    RadarDataCat48Handler device3_cat048(&radarQueue);

    // Device 4: CAT 062 → TrackData
    TrackDataCat62Handler device4_cat062(&trackQueue);

    qDebug() << "Handlers created:";
    qDebug() << "  Device 1: CAT" << device1_cat002.categoryNumber() << "-> SignalProcessing";
    qDebug() << "  Device 2: CAT" << device2_cat008.categoryNumber() << "-> SignalProcessing";
    qDebug() << "  Device 3: CAT" << device3_cat048.categoryNumber() << "-> RadarData";
    qDebug() << "  Device 4: CAT" << device4_cat062.categoryNumber() << "-> TrackData";
    qDebug() << "";

    // ---- Step 3: Start consumer threads ----
    std::atomic<bool> running(true);

    std::thread signalConsumer(consumerThread<SignalProcessing>,
                               "SignalConsumer", &signalQueue, &running,
                               printSignalProcessing);

    std::thread radarConsumer(consumerThread<RadarData>,
                              "RadarConsumer", &radarQueue, &running,
                              printRadarData);

    std::thread trackConsumer(consumerThread<TrackData>,
                              "TrackConsumer", &trackQueue, &running,
                              printTrackData);

    qDebug() << "Consumer threads started\n";

    // ---- Step 4: Simulate receiving data from TCP ----
    qDebug() << "--- Simulating TCP data reception ---\n";

    // Simulate: Device 1 receives CAT 002 data
    {
        QByteArray rawData = buildSimulatedCat002();
        qDebug() << "Device 1: Feeding" << rawData.size() << "bytes of CAT 002 data";
        device1_cat002.feedData(rawData);
    }

    // Simulate: Device 2 receives CAT 008 weather data
    {
        QByteArray rawData = buildSimulatedCat008();
        qDebug() << "Device 2: Feeding" << rawData.size() << "bytes of CAT 008 data";
        device2_cat008.feedData(rawData);
    }

    // Simulate: Device 3 receives CAT 048 radar data
    {
        QByteArray rawData = buildSimulatedCat048();
        qDebug() << "Device 3: Feeding" << rawData.size() << "bytes of CAT 048 data";
        device3_cat048.feedData(rawData);
    }

    // Simulate: Device 4 receives CAT 062 track data
    {
        QByteArray rawData = buildSimulatedCat062();
        qDebug() << "Device 4: Feeding" << rawData.size() << "bytes of CAT 062 data";
        device4_cat062.feedData(rawData);
    }

    qDebug() << "\n--- Simulating incremental/fragmented TCP reception ---\n";

    // Simulate fragmented data: split a CAT 002 message into two TCP segments
    {
        QByteArray fullData = buildSimulatedCat002();
        int splitPoint = fullData.size() / 2;
        QByteArray part1 = fullData.left(splitPoint);
        QByteArray part2 = fullData.mid(splitPoint);

        qDebug() << "Device 1: Feeding fragmented CAT 002 ("
                 << part1.size() << "+" << part2.size() << "bytes)";
        device1_cat002.feedData(part1);

        // Small delay simulating network latency
        std::this_thread::sleep_for(std::chrono::milliseconds(50));

        device1_cat002.feedData(part2);
    }

    // Simulate multiple messages concatenated (as in TCP stream)
    {
        QByteArray combined;
        combined.append(buildSimulatedCat048());
        combined.append(buildSimulatedCat048());

        qDebug() << "Device 3: Feeding 2 concatenated CAT 048 messages ("
                 << combined.size() << "bytes total)";
        device3_cat048.feedData(combined);
    }

    // ---- Step 5: Wait for processing and shut down ----
    std::this_thread::sleep_for(std::chrono::seconds(2));

    qDebug() << "\n--- Shutting down ---";
    running.store(false);

    signalConsumer.join();
    radarConsumer.join();
    trackConsumer.join();

    qDebug() << "\nFinal queue sizes:";
    qDebug() << "  SignalProcessing:" << signalQueue.size() << "remaining";
    qDebug() << "  RadarData:       " << radarQueue.size() << "remaining";
    qDebug() << "  TrackData:       " << trackQueue.size() << "remaining";

    qDebug() << "\n=== Done ===";

    return 0;
}
