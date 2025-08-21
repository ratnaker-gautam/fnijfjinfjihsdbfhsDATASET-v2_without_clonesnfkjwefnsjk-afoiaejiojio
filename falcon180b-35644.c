//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double lat;
    double lon;
    double alt;
} GPS_Location;

void GPS_Simulation(GPS_Location *gps_data, int num_readings) {
    srand(time(NULL));
    for (int i = 0; i < num_readings; i++) {
        gps_data[i].lat = rand() % 180 - 90;
        gps_data[i].lon = rand() % 360 - 180;
        gps_data[i].alt = rand() % 1000;
    }
}

void Calculate_Distance(GPS_Location point1, GPS_Location point2, double *distance) {
    double d_lat = point2.lat - point1.lat;
    double d_lon = point2.lon - point1.lon;
    double a = sin(d_lat / 2) * sin(d_lat / 2) + cos(point1.lat * PI / 180) * cos(point2.lat * PI / 180) * sin(d_lon / 2) * sin(d_lon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double r = 6371; // Earth's radius in km
    *distance = r * c; // Distance in km
}

void GPS_Navigation(GPS_Location start_point, GPS_Location end_point, double *distance, double *time_taken) {
    double speed = 100; // km/h
    double time = (*distance) / speed;
    *time_taken = time;
}

int main() {
    int num_readings = 10;
    GPS_Location gps_data[num_readings];
    GPS_Simulation(gps_data, num_readings);

    double total_distance = 0;
    double total_time_taken = 0;

    for (int i = 0; i < num_readings - 1; i++) {
        double distance;
        double time_taken;
        Calculate_Distance(gps_data[i], gps_data[i + 1], &distance);
        GPS_Navigation(gps_data[i], gps_data[i + 1], &distance, &time_taken);
        total_distance += distance;
        total_time_taken += time_taken;
    }

    printf("Total Distance: %.2f km\n", total_distance);
    printf("Total Time Taken: %.2f hours\n", total_time_taken);

    return 0;
}