//MISTRAL-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>
#define GPS_DATA_SIZE 100

typedef struct {
    double latitude;
    double longitude;
    double speed;
    double heading;
    double altitude;
    double sat_signal_strength;
    char timestamp[20];
} gps_data;

void generate_random_gps_data(gps_data* gps) {
    time_t rawtime;
    struct tm * timeinfo;

    time(&rawtime);
    timeinfo = localtime(&rawtime);

    gps->latitude = (double) (rand() / (double) RAND_MAX) * 180.0 - 90.0;
    gps->longitude = (double) (rand() / (double) RAND_MAX) * 360.0;
    gps->speed = (double) (rand() / (double) RAND_MAX) * 60.0;
    gps->heading = (double) (rand() / (double) RAND_MAX) * 360.0;
    gps->altitude = (double) (rand() / (double) RAND_MAX) * 10000.0;
    gps->sat_signal_strength = (double) (rand() % 101) / 100.0;

    strftime(gps->timestamp, sizeof(gps->timestamp), "%Y-%m-%d %H:%M:%S", timeinfo);
}

int main(void) {
    int i;
    gps_data gps_data_array[GPS_DATA_SIZE];

    for (i = 0; i < GPS_DATA_SIZE; i++) {
        generate_random_gps_data(&gps_data_array[i]);
        printf("GPS Data %d:\n", i+1);
        printf("Latitude: %.2f\n", gps_data_array[i].latitude);
        printf("Longitude: %.2f\n", gps_data_array[i].longitude);
        printf("Speed: %.1f km/h\n", gps_data_array[i].speed * 3.6);
        printf("Heading: %.2f degrees\n", gps_data_array[i].heading);
        printf("Altitude: %.2f m\n", gps_data_array[i].altitude);
        printf("Satellite Signal Strength: %.1f dB\n", gps_data_array[i].sat_signal_strength * 10);
        printf("Timestamp: %s\n", gps_data_array[i].timestamp);
        printf("\n");
    }

    return 0;
}