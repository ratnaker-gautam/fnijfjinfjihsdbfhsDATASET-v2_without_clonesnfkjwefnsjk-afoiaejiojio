//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <math.h>

#define GPS_UPDATE_RATE 1000 // ms
#define GPS_UPDATE_DISTANCE 10 // m
#define GPS_MAX_SPEED 100 // km/h

typedef struct {
    double lat;
    double lon;
    double alt;
    double speed;
    double heading;
} gps_data;

gps_data get_gps_data() {
    static double lat = 37.7749;
    static double lon = -122.4194;
    static double alt = 0;
    static double speed = 0;
    static double heading = 0;

    // Update speed and heading
    speed = GPS_MAX_SPEED * (rand() / (RAND_MAX + 1.0));
    heading = 2 * M_PI * (rand() / (RAND_MAX + 1.0));

    // Update position
    lat += GPS_UPDATE_DISTANCE * sin(heading) / 111111;
    lon += GPS_UPDATE_DISTANCE * cos(heading) / 111111;

    gps_data data = { .lat = lat, .lon = lon, .alt = alt, .speed = speed, .heading = heading };
    return data;
}

int main() {
    // Initialize terminal
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    // Main loop
    while (1) {
        // Get GPS data
        gps_data data = get_gps_data();

        // Print GPS data
        printf("Lat: %.6f Lon: %.6f Alt: %.2f Speed: %.2f Heading: %.2f\n", data.lat, data.lon, data.alt, data.speed, data.heading);

        // Wait for next update
        usleep(GPS_UPDATE_RATE * 1000);
    }

    // Restore terminal
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

    return 0;
}