//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define TRUE 1
#define FALSE 0

typedef struct {
    double lat;  // latitude in degrees
    double lon;  // longitude in degrees
    double alt;  // altitude in meters
} WGS84_Vector3d;

typedef struct {
    double x;  // cartesian X coordinate in meters
    double y;  // cartesian Y coordinate in meters
    double z;  // cartesian Z coordinate in meters
} ECEF_Vector3d;

typedef struct {
    WGS84_Vector3d startPoint;
    WGS84_Vector3d endPoint;
    double totalDistance;
    double bearing; // in degrees
} GPXTrackSegment;

// Function to convert WGS84 coordinates to ECEF coordinates
ECEF_Vector3d wgs84_to_ecef(WGS84_Vector3d wgs84) {
    double a = 6378137.0; // equatorial radius of the Earth in meters
    double b = 6356752.3142; // polar radius of the Earth in meters
    double f = (a - b) / a; // flattening of the Earth

    double N = a / sqrt(1.0 - f * f * sin(wgs84.lat * M_PI / 180.0) * sin(wgs84.lat * M_PI / 180.0));
    double cosLat = cos(wgs84.lat * M_PI / 180.0);
    double sinLat = sin(wgs84.lat * M_PI / 180.0);
    double cosLon = cos(wgs84.lon * M_PI / 180.0);
    double sinLon = sin(wgs84.lon * M_PI / 180.0);

    ECEF_Vector3d ecef = {
        (N + wgs84.alt) * cosLat * cosLon,
        (N + wgs84.alt) * cosLat * sinLon,
        ((1.0 - f) * N + wgs84.alt) * sinLat
    };

    return ecef;
}

// Function to calculate the distance between two WGS84 coordinates
double wgs84_distance(WGS84_Vector3d point1, WGS84_Vector3d point2) {
    ECEF_Vector3d ecef1 = wgs84_to_ecef(point1);
    ECEF_Vector3d ecef2 = wgs84_to_ecef(point2);

    double dx = ecef2.x - ecef1.x;
    double dy = ecef2.y - ecef1.y;
    double dz = ecef2.z - ecef1.z;

    return sqrt(dx * dx + dy * dy + dz * dz);
}

// Function to calculate the bearing between two WGS84 coordinates
double wgs84_bearing(WGS84_Vector3d point1, WGS84_Vector3d point2) {
    ECEF_Vector3d ecef1 = wgs84_to_ecef(point1);
    ECEF_Vector3d ecef2 = wgs84_to_ecef(point2);

    double dx = ecef2.x - ecef1.x;
    double dy = ecef2.y - ecef1.y;

    return atan2(dy, dx) * 180.0 / M_PI;
}

// Function to simulate GPS navigation
void gps_navigation(GPXTrackSegment trackSegment) {
    // Initialize the current position
    WGS84_Vector3d currentPosition = trackSegment.startPoint;

    // Initialize the total distance traveled
    double totalDistanceTraveled = 0.0;

    // Initialize the previous bearing
    double previousBearing = 0.0;

    // While the current position is not equal to the end point
    while (currentPosition.lat != trackSegment.endPoint.lat || currentPosition.lon != trackSegment.endPoint.lon) {
        // Calculate the distance to the next waypoint
        double distanceToNextWaypoint = wgs84_distance(currentPosition, trackSegment.endPoint);

        // Calculate the bearing to the next waypoint
        double bearingToNextWaypoint = wgs84_bearing(currentPosition, trackSegment.endPoint);

        // If the bearing to the next waypoint is different from the previous bearing, update the total distance traveled and the previous bearing
        if (bearingToNextWaypoint != previousBearing) {
            totalDistanceTraveled += distanceToNextWaypoint;
            previousBearing = bearingToNextWaypoint;
        }

        // Update the current position
        currentPosition.lat += distanceToNextWaypoint * cos(bearingToNextWaypoint * M_PI / 180.0) / 111111.0;
        currentPosition.lon += distanceToNextWaypoint * sin(bearingToNextWaypoint * M_PI / 180.0) / (111111.0 * cos(currentPosition.lat * M_PI / 180.0));
        currentPosition.alt += distanceToNextWaypoint * sin(bearingToNextWaypoint * M_PI / 180.0) / 111111.0;
    }

    // Update the total distance traveled
    trackSegment.totalDistance = totalDistanceTraveled;

    // Update the bearing
    trackSegment.bearing = previousBearing;
}

int main() {
    // Define the start and end points of the track segment
    WGS84_Vector3d startPoint = { 40.7128, -74.0059, 0.0 };
    WGS84_Vector3d endPoint = { 40.7064, -74.0127, 0.0 };

    // Create a GPX track segment
    GPXTrackSegment trackSegment = {
        startPoint,
        endPoint,
        0.0,
        0.0
    };

    // Simulate GPS navigation
    gps_navigation(trackSegment);

    // Print the total distance traveled and the bearing
    printf("Total distance traveled: %f meters\n", trackSegment.totalDistance);
    printf("Bearing: %f degrees\n", trackSegment.bearing);

    return 0;
}