//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: artistic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<math.h>

#define PI 3.14159265
#define EARTH_RADIUS 6371.0
#define GPS_SPEED_LIMIT 100

//GPS Coordinates
struct GPS_Coordinate {
    double latitude;
    double longitude;
};

//GPS Position
struct GPS_Position {
    struct GPS_Coordinate current;
    struct GPS_Coordinate destination;
    double speed;
};

int main() {
    srand(time(NULL)); //initialize random seed
    struct GPS_Position gps_position;

    //initialize starting position
    gps_position.current.latitude = rand() % 180 - 90;
    gps_position.current.longitude = rand() % 360 - 180;

    //initialize destination position
    gps_position.destination.latitude = rand() % 180 - 90;
    gps_position.destination.longitude = rand() % 360 - 180;

    //initialize speed
    gps_position.speed = rand() % 101;

    printf("Starting Position: (%lf, %lf)\n", gps_position.current.latitude, gps_position.current.longitude);
    printf("Destination: (%lf, %lf)\n", gps_position.destination.latitude, gps_position.destination.longitude);
    printf("Speed: %lf km/h\n", gps_position.speed);

    //simulate GPS navigation
    while(gps_position.current.latitude!= gps_position.destination.latitude || gps_position.current.longitude!= gps_position.destination.longitude) {
        double distance = sqrt(pow((gps_position.destination.latitude - gps_position.current.latitude), 2) + pow((gps_position.destination.longitude - gps_position.current.longitude), 2));
        double bearing = atan2(gps_position.destination.longitude - gps_position.current.longitude, gps_position.destination.latitude - gps_position.current.latitude);
        double dx = gps_position.speed * cos(bearing);
        double dy = gps_position.speed * sin(bearing);
        gps_position.current.latitude += dx / EARTH_RADIUS;
        gps_position.current.longitude += dy / EARTH_RADIUS;
        if(gps_position.speed > GPS_SPEED_LIMIT) {
            printf("Slow down!\n");
        }
        printf("Current Position: (%lf, %lf)\n", gps_position.current.latitude, gps_position.current.longitude);
        printf("Distance to Destination: %lf km\n", distance);
        printf("Bearing to Destination: %lf degrees\n", bearing * 180 / PI);
        printf("Speed: %lf km/h\n", gps_position.speed);
    }

    printf("Destination reached!\n");

    return 0;
}