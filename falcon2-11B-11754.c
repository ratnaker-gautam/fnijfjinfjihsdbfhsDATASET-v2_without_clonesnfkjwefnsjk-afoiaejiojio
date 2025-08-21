//Falcon2-11B DATASET v1.0 Category: GPS Navigation Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_STATION 10
#define MAX_WAYPOINT 100
#define MAX_LINE 100

struct Station {
    int station_id;
    double latitude;
    double longitude;
    char name[20];
};

struct Waypoint {
    int waypoint_id;
    int station_id;
    char name[20];
};

struct Line {
    int line_id;
    int start_station;
    int end_station;
    int distance;
    char name[20];
};

int main() {
    // create station list
    struct Station stations[MAX_STATION];
    int num_stations = 0;
    stations[num_stations++].station_id = 1;
    stations[num_stations++].latitude = 37.4419;
    stations[num_stations++].longitude = -122.1419;
    strcpy(stations[num_stations++].name, "San Francisco");

    stations[num_stations++].station_id = 2;
    stations[num_stations++].latitude = 37.7749;
    stations[num_stations++].longitude = -122.4199;
    strcpy(stations[num_stations++].name, "Los Angeles");

    stations[num_stations++].station_id = 3;
    stations[num_stations++].latitude = 37.7519;
    stations[num_stations++].longitude = -122.3749;
    strcpy(stations[num_stations++].name, "San Jose");

    stations[num_stations++].station_id = 4;
    stations[num_stations++].latitude = 37.7579;
    stations[num_stations++].longitude = -122.2999;
    strcpy(stations[num_stations++].name, "Oakland");

    stations[num_stations++].station_id = 5;
    stations[num_stations++].latitude = 38.4779;
    stations[num_stations++].longitude = -122.2479;
    strcpy(stations[num_stations++].name, "Sacramento");

    stations[num_stations++].station_id = 6;
    stations[num_stations++].latitude = 38.6519;
    stations[num_stations++].longitude = -121.5199;
    strcpy(stations[num_stations++].name, "Stockton");

    stations[num_stations++].station_id = 7;
    stations[num_stations++].latitude = 40.7639;
    stations[num_stations++].longitude = -119.4919;
    strcpy(stations[num_stations++].name, "Reno");

    stations[num_stations++].station_id = 8;
    stations[num_stations++].latitude = 42.4699;
    stations[num_stations++].longitude = -122.1619;
    strcpy(stations[num_stations++].name, "Portland");

    stations[num_stations++].station_id = 9;
    stations[num_stations++].latitude = 45.0169;
    stations[num_stations++].longitude = -122.5969;
    strcpy(stations[num_stations++].name, "Seattle");

    stations[num_stations++].station_id = 10;
    stations[num_stations++].latitude = 48.5459;
    stations[num_stations++].longitude = -117.5829;
    strcpy(stations[num_stations++].name, "Spokane");

    // create waypoint list
    struct Waypoint waypoints[MAX_WAYPOINT];
    int num_waypoints = 0;
    waypoints[num_waypoints++].waypoint_id = 1;
    waypoints[num_waypoints++].station_id = 1;
    strcpy(waypoints[num_waypoints++].name, "San Francisco");

    waypoints[num_waypoints++].waypoint_id = 2;
    waypoints[num_waypoints++].station_id = 2;
    strcpy(waypoints[num_waypoints++].name, "Los Angeles");

    waypoints[num_waypoints++].waypoint_id = 3;
    waypoints[num_waypoints++].station_id = 3;
    strcpy(waypoints[num_waypoints++].name, "San Jose");

    waypoints[num_waypoints++].waypoint_id = 4;
    waypoints[num_waypoints++].station_id = 4;
    strcpy(waypoints[num_waypoints++].name, "Oakland");

    waypoints[num_waypoints++].waypoint_id = 5;
    waypoints[num_waypoints++].station_id = 5;
    strcpy(waypoints[num_waypoints++].name, "Sacramento");

    waypoints[num_waypoints++].waypoint_id = 6;
    waypoints[num_waypoints++].station_id = 6;
    strcpy(waypoints[num_waypoints++].name, "Stockton");

    waypoints[num_waypoints++].waypoint_id = 7;
    waypoints[num_waypoints++].station_id = 7;
    strcpy(waypoints[num_waypoints++].name, "Reno");

    waypoints[num_waypoints++].waypoint_id = 8;
    waypoints[num_waypoints++].station_id = 8;
    strcpy(waypoints[num_waypoints++].name, "Portland");

    waypoints[num_waypoints++].waypoint_id = 9;
    waypoints[num_waypoints++].station_id = 9;
    strcpy(waypoints[num_waypoints++].name, "Seattle");

    waypoints[num_waypoints++].waypoint_id = 10;
    waypoints[num_waypoints++].station_id = 10;
    strcpy(waypoints[num_waypoints++].name, "Spokane");

    // create line list
    struct Line lines[MAX_LINE];
    int num_lines = 0;
    lines[num_lines++].line_id = 1;
    lines[num_lines++].start_station = 1;
    lines[num_lines++].end_station = 2;
    lines[num_lines++].distance = 0.5;
    strcpy(lines[num_lines++].name, "San Francisco to Los Angeles");

    lines[num_lines++].line_id = 2;
    lines[num_lines++].start_station = 2;
    lines[num_lines++].end_station = 3;
    lines[num_lines++].distance = 0.6;
    strcpy(lines[num_lines++].name, "Los Angeles to San Jose");

    lines[num_lines++].line_id = 3;
    lines[num_lines++].start_station = 3;
    lines[num_lines++].end_station = 4;
    lines[num_lines++].distance = 0.7;
    strcpy(lines[num_lines++].name, "San Jose to Oakland");

    lines[num_lines++].line_id = 4;
    lines[num_lines++].start_station = 4;
    lines[num_lines++].end_station = 5;
    lines[num_lines++].distance = 0.8;
    strcpy(lines[num_lines++].name, "Oakland to Sacramento");

    lines[num_lines++].line_id = 5;
    lines[num_lines++].start_station = 5;
    lines[num_lines++].end_station = 6;
    lines[num_lines++].distance = 0.9;
    strcpy(lines[num_lines++].name, "Sacramento to Stockton");

    lines[num_lines++].line_id = 6;
    lines[num_lines++].start_station = 6;
    lines[num_lines++].end_station = 7;
    lines[num_lines++].distance = 1.0;
    strcpy(lines[num_lines++].name, "Stockton to Reno");

    lines[num_lines++].line_id = 7;
    lines[num_lines++].start_station = 7;
    lines[num_lines++].end_station = 8;
    lines[num_lines++].distance = 1.1;
    strcpy(lines[num_lines++].name, "Reno to Portland");

    lines[num_lines++].line_id = 8;
    lines[num_lines++].start_station = 8;
    lines[num_lines++].end_station = 9;
    lines[num_lines++].distance = 1.2;
    strcpy(lines[num_lines++].name, "Portland to Seattle");

    lines[num_lines++].line_id = 9;
    lines[num_lines++].start_station = 9;
    lines[num_lines++].end_station = 10;
    lines[num_lines++].distance = 1.3;
    strcpy(lines[num_lines++].name, "Seattle to Spokane");

    printf("GPS Navigation Simulation\n");
    printf("1. San Francisco (37.4419, -122.1419)\n");
    printf("2. Los Angeles (37.7749, -122.4199)\n");
    printf("3. San Jose (37.7519, -122.3749)\n");
    printf("4. Oakland (37.7579, -122.2999)\n");
    printf("5. Sacramento (38.4779, -121.5199)\n");
    printf("6. Stockton (38.6519, -121.5199)\n");
    printf("7. Reno (40.7639, -119.4919)\n");
    printf("8. Portland (42.4699, -122.1619)\n");
    printf("9. Seattle (45.0169, -122.5969)\n");
    printf("10. Spokane (48.5459, -117.5829)\n");

    printf("\nWaypoints:\n");
    for (int i = 0; i < num_waypoints; i++) {
        printf("Waypoint %d: %s\n", i + 1, waypoints[i].name);
    }

    printf("\nLines:\n");
    for (int i = 0; i < num_lines; i++) {
        printf("Line %d: %s\n", i + 1, lines[i].name);
    }

    return 0;
}