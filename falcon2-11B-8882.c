//Falcon2-11B DATASET v1.0 Category: GPS Navigation Simulation ; Style: realistic
#include<stdio.h>
#include<math.h>
#include<stdlib.h>
#include<string.h>

struct Coordinate {
  double lat;
  double lon;
};

struct Course {
  double heading;
  double speed;
};

struct waypoint {
  struct Coordinate location;
  struct Course course;
};

void parse_waypoint(char *line, struct waypoint *wp) {
    char *ptr = strtok(line, ",");
    wp->location.lat = atof(ptr);
    ptr = strtok(NULL, ",");
    wp->location.lon = atof(ptr);
    ptr = strtok(NULL, ",");
    wp->course.heading = atof(ptr);
    ptr = strtok(NULL, ",");
    wp->course.speed = atof(ptr);
}

struct waypoint create_waypoint(double lat, double lon, double heading, double speed) {
    struct waypoint wp;
    wp.location.lat = lat;
    wp.location.lon = lon;
    wp.course.heading = heading;
    wp.course.speed = speed;
    return wp;
}

int main() {
    struct waypoint wp;
    char line[1024];

    while (fgets(line, sizeof(line), stdin)!= NULL) {
        parse_waypoint(line, &wp);
        // Do something with the parsed waypoint
        printf("Current location: %lf, %lf\n", wp.location.lat, wp.location.lon);
        printf("Current course: %lf, %lf\n", wp.course.heading, wp.course.speed);
    }

    return 0;
}