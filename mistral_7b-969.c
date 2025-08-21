//MISTRAL-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>

#define GPS_DATA_SIZE 100
#define UPDATE_RATE 100 // Hz

struct gps_data {
    float latitude;
    float longitude;
    float altitude;
    float speed;
    float heading;
    time_t timestamp;
};

void generate_gps_data(struct gps_data* gps_data, bool is_valid) {
    static int index = 0;

    gps_data->timestamp = time(NULL);
    gps_data->latitude = (is_valid) ? (37.7749 + 0.001 * sin(2 * M_PI * index / GPS_DATA_SIZE)) : NAN;
    gps_data->longitude = (is_valid) ? (-122.3851 + 0.001 * cos(2 * M_PI * index / GPS_DATA_SIZE)) : NAN;
    gps_data->altitude = (is_valid) ? (10 + rand() % 10) : NAN;
    gps_data->speed = (is_valid) ? (10 + rand() % 15) : NAN;
    gps_data->heading = (is_valid) ? (rand() % 360) : NAN;

    index++;
    if (index >= GPS_DATA_SIZE) index = 0;
}

int main() {
    struct gps_data gps_data;
    bool is_valid = true;
    int counter = 0;

    while (true) {
        generate_gps_data(&gps_data, is_valid);

        printf("Timestamp: %s\n", ctime(&gps_data.timestamp));
        printf("Latitude: %f\n", gps_data.latitude);
        printf("Longitude: %f\n", gps_data.longitude);
        printf("Altitude: %f m\n", gps_data.altitude);
        printf("Speed: %f km/h\n", gps_data.speed);
        printf("Heading: %f°\n\n", gps_data.heading);

        is_valid = !is_valid;
        sleep(1.0 / UPDATE_RATE);
        counter++;

        if (counter >= 1000) break;
    }

    return 0;
}