//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define GPS coordinates
struct GPSCoord {
    double latitude;
    double longitude;
};

// Define map coordinates
struct MapCoord {
    int x;
    int y;
};

// Define GPS functions
struct GPSCoord GPS_getLocation() {
    struct GPSCoord coord;
    coord.latitude = rand() % 180 - 90;
    coord.longitude = rand() % 360 - 180;
    return coord;
}

void GPS_updateLocation(struct GPSCoord* coord) {
    coord->latitude += rand() % 10 - 5;
    coord->longitude += rand() % 10 - 5;
}

// Define map functions
void Map_initialize(int width, int height) {
    printf("Initializing map...\n");
}

void Map_update(struct GPSCoord gpsCoord, struct MapCoord* mapCoord) {
    double x = (gpsCoord.longitude + 180) / 360 * (double)mapCoord->x;
    double y = (gpsCoord.latitude + 90) / 180 * (double)mapCoord->y;

    mapCoord->x = (int)x;
    mapCoord->y = (int)y;
}

// Define simulation functions
void Sim_initialize(int width, int height) {
    srand(time(NULL));
    printf("Initializing simulation...\n");
}

void Sim_update(struct GPSCoord gpsCoord, struct MapCoord mapCoord) {
    printf("Updating location...\n");
    GPS_updateLocation(&gpsCoord);
    Map_update(gpsCoord, &mapCoord);
}

// Define main program
int main() {
    int width = 800;
    int height = 600;

    Sim_initialize(width, height);
    Map_initialize(width, height);

    struct GPSCoord gpsCoord = GPS_getLocation();
    struct MapCoord mapCoord = {0, 0};

    while (1) {
        Sim_update(gpsCoord, mapCoord);
        printf("Latitude: %.2f\nLongitude: %.2f\n", gpsCoord.latitude, gpsCoord.longitude);
        printf("X: %d\nY: %d\n", mapCoord.x, mapCoord.y);
        usleep(100000);
    }

    return 0;
}