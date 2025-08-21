//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

// GPS Coordinates
#define LAT_MIN -90
#define LAT_MAX 90
#define LON_MIN -180
#define LON_MAX 180

// GPS Data
struct gps_data {
    double latitude;
    double longitude;
    char location[50];
};

// GPS Functions
void gps_init(struct gps_data *gps);
void gps_update(struct gps_data *gps);
void gps_display(struct gps_data *gps);

// GPS Initialization
void gps_init(struct gps_data *gps) {
    gps->latitude = rand() % (LAT_MAX - LAT_MIN + 1) + LAT_MIN;
    gps->longitude = rand() % (LON_MAX - LON_MIN + 1) + LON_MIN;
    sprintf(gps->location, "You are at %.2f, %.2f", gps->latitude, gps->longitude);
}

// GPS Update
void gps_update(struct gps_data *gps) {
    gps->latitude += rand() % 6 - 3;
    gps->longitude += rand() % 6 - 3;
    if (gps->latitude < LAT_MIN) {
        gps->latitude = LAT_MIN;
    } else if (gps->latitude > LAT_MAX) {
        gps->latitude = LAT_MAX;
    }
    if (gps->longitude < LON_MIN) {
        gps->longitude = LON_MIN;
    } else if (gps->longitude > LON_MAX) {
        gps->longitude = LON_MAX;
    }
    sprintf(gps->location, "You are at %.2f, %.2f", gps->latitude, gps->longitude);
}

// GPS Display
void gps_display(struct gps_data *gps) {
    printf("Current location: %s\n", gps->location);
}

// Main Function
int main() {
    srand(time(0));
    struct gps_data gps;
    gps_init(&gps);
    while (1) {
        system("clear");
        gps_display(&gps);
        sleep(1);
        gps_update(&gps);
    }
    return 0;
}