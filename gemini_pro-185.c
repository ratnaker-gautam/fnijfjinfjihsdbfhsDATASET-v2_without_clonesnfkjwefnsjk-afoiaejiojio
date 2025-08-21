//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double lat;
    double lon;
} Coordinate;

typedef struct {
    Coordinate current;
    Coordinate destination;
} GPSData;

void initGPSData(GPSData *data, double lat, double lon, double dest_lat, double dest_lon) {
    data->current.lat = lat;
    data->current.lon = lon;
    data->destination.lat = dest_lat;
    data->destination.lon = dest_lon;
}

double distance(Coordinate a, Coordinate b) {
    double dLat = (b.lat - a.lat) * PI / 180.0;
    double dLon = (b.lon - a.lon) * PI / 180.0;
    double a1 = sin(dLat / 2) * sin(dLat / 2) +
                cos(a.lat * PI / 180.0) * cos(b.lat * PI / 180.0) *
                sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a1), sqrt(1 - a1));
    return 6371 * c;
}

double bearing(Coordinate a, Coordinate b) {
    double dLon = (b.lon - a.lon) * PI / 180.0;
    return atan2(sin(dLon) * cos(b.lat * PI / 180.0),
                 cos(a.lat * PI / 180.0) * sin(b.lat * PI / 180.0) -
                 sin(a.lat * PI / 180.0) * cos(b.lat * PI / 180.0) * cos(dLon));
}

void updateGPSData(GPSData *data, double speed, double time) {
    double distance_to_destination = distance(data->current, data->destination);
    if (distance_to_destination <= speed * time) {
        // Destination reached
        data->current.lat = data->destination.lat;
        data->current.lon = data->destination.lon;
        return;
    }

    // Calculate new coordinates
    double bearing_to_destination = bearing(data->current, data->destination);
    double new_lat = data->current.lat + speed * time * sin(bearing_to_destination) / 111111.1;
    double new_lon = data->current.lon + speed * time * cos(bearing_to_destination) / (111111.1 * cos(data->current.lat * PI / 180.0));

    data->current.lat = new_lat;
    data->current.lon = new_lon;
}

int main() {
    GPSData data;
    initGPSData(&data, 40.76, -73.98, 40.74, -74.01);
    double speed = 50; // km/h

    while (distance(data.current, data.destination) > 0.1) {
        updateGPSData(&data, speed, 1);
        printf("Current position: %.6f, %.6f\n", data.current.lat, data.current.lon);
    }

    printf("Destination reached!\n");

    return 0;
}