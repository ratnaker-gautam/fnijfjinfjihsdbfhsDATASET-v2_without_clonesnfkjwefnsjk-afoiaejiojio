//Falcon2-11B DATASET v1.0 Category: GPS Navigation Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.141592653589793

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point start;
    Point end;
} Location;

int distance(Point p1, Point p2) {
    return sqrt((p1.x - p2.x)*(p1.x - p2.x) + (p1.y - p2.y)*(p1.y - p2.y));
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <start_point_file> <end_point_file>\n", argv[0]);
        return 1;
    }

    FILE *start_file = fopen(argv[1], "r");
    if (start_file == NULL) {
        printf("Unable to open start point file.\n");
        return 1;
    }

    FILE *end_file = fopen(argv[2], "r");
    if (end_file == NULL) {
        printf("Unable to open end point file.\n");
        return 1;
    }

    Location start_location;
    Location end_location;

    fscanf(start_file, "%d %d", &start_location.start.x, &start_location.start.y);
    fscanf(end_file, "%d %d", &end_location.end.x, &end_location.end.y);

    printf("Start location: %d %d\n", start_location.start.x, start_location.start.y);
    printf("End location: %d %d\n", end_location.end.x, end_location.end.y);

    int current_distance = distance(start_location.start, end_location.end);
    int total_distance = current_distance;

    Point current_location;
    Point next_location;

    while (total_distance > 0) {
        current_location = start_location.start;
        next_location = end_location.end;

        int step_x = (next_location.x - current_location.x) / total_distance;
        int step_y = (next_location.y - current_location.y) / total_distance;

        int x_offset = (rand() % 10) - 5;
        int y_offset = (rand() % 10) - 5;

        current_location.x += step_x + x_offset;
        current_location.y += step_y + y_offset;

        total_distance -= distance(current_location, next_location);
        if (total_distance < 0) {
            total_distance = distance(current_location, next_location);
        }

        current_location = next_location;
        next_location = end_location.end;

        step_x = (next_location.x - current_location.x) / total_distance;
        step_y = (next_location.y - current_location.y) / total_distance;

        x_offset = (rand() % 10) - 5;
        y_offset = (rand() % 10) - 5;

        current_location.x += step_x + x_offset;
        current_location.y += step_y + y_offset;

        total_distance -= distance(current_location, next_location);
        if (total_distance < 0) {
            total_distance = distance(current_location, next_location);
        }

        printf("Step: %d, %d\n", step_x, step_y);
        printf("Current location: %d %d\n", current_location.x, current_location.y);
        printf("Next location: %d %d\n", next_location.x, next_location.y);
    }

    return 0;
}