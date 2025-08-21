//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_LATITUDE 90
#define MAX_LONGITUDE 180

typedef struct {
    double latitude;
    double longitude;
} Coordinate;

Coordinate current_position = {0, 0};
bool is_navigating = false;

void move_north(double distance) {
    if (!is_navigating) {
        return;
    }

    if (current_position.latitude + distance > MAX_LATITUDE) {
        current_position.latitude = MAX_LATITUDE;
    } else {
        current_position.latitude += distance;
    }
}

void move_south(double distance) {
    if (!is_navigating) {
        return;
    }

    if (current_position.latitude - distance < -MAX_LATITUDE) {
        current_position.latitude = -MAX_LATITUDE;
    } else {
        current_position.latitude -= distance;
    }
}

void move_east(double distance) {
    if (!is_navigating) {
        return;
    }

    if (current_position.longitude + distance > MAX_LONGITUDE) {
        current_position.longitude = MAX_LONGITUDE;
    } else {
        current_position.longitude += distance;
    }
}

void move_west(double distance) {
    if (!is_navigating) {
        return;
    }

    if (current_position.longitude - distance < -MAX_LONGITUDE) {
        current_position.longitude = -MAX_LONGITUDE;
    } else {
        current_position.longitude -= distance;
    }
}

void start_navigation() {
    is_navigating = true;
}

void stop_navigation() {
    is_navigating = false;
}

void print_current_position() {
    printf("Current position: (%lf, %lf)\n", current_position.latitude, current_position.longitude);
}

int main() {
    start_navigation();

    move_north(10);
    move_east(20);
    move_south(5);
    move_west(15);

    print_current_position();

    stop_navigation();

    return 0;
}