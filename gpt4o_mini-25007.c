//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define PI 3.14159265358979323846
#define INITIAL_HEIGHT 0
#define INITIAL_SPEED 0
#define INITIAL_HORIZONTAL_POSITION 0
#define INITIAL_VERTICAL_POSITION 0

typedef struct {
    double height; // Current height of the drone
    double speed;  // Current speed of the drone
    double horizontal_position; // X position
    double vertical_position;   // Y position
} Drone;

void initialize_drone(Drone *drone) {
    drone->height = INITIAL_HEIGHT;
    drone->speed = INITIAL_SPEED;
    drone->horizontal_position = INITIAL_HORIZONTAL_POSITION;
    drone->vertical_position = INITIAL_VERTICAL_POSITION;
}

void ascend(Drone *drone, double height) {
    drone->height += height;
    printf("Ascending to height: %.2f meters\n", drone->height);
}

void descend(Drone *drone, double height) {
    if (drone->height - height >= 0) {
        drone->height -= height;
        printf("Descending to height: %.2f meters\n", drone->height);
    } else {
        printf("Cannot descend below ground level!\n");
    }
}

void change_speed(Drone *drone, double speed) {
    drone->speed = speed;
    printf("Speed set to: %.2f m/s\n", drone->speed);
}

void move_drone(Drone *drone, double angle_degrees, double distance) {
    double angle_radians = angle_degrees * (PI / 180);
    double dx = distance * cos(angle_radians);
    double dy = distance * sin(angle_radians);
    
    drone->horizontal_position += dx;
    drone->vertical_position += dy;

    printf("Moved to horizontal position: %.2f, vertical position: %.2f\n",
           drone->horizontal_position, drone->vertical_position);
}

void display_drone_status(Drone *drone) {
    printf("Drone Status:\n");
    printf("Height: %.2f meters\n", drone->height);
    printf("Speed: %.2f m/s\n", drone->speed);
    printf("Horizontal Position: %.2f\n", drone->horizontal_position);
    printf("Vertical Position: %.2f\n\n", drone->vertical_position);
}

int main() {
    Drone my_drone;
    initialize_drone(&my_drone);

    display_drone_status(&my_drone);

    ascend(&my_drone, 10.0);
    change_speed(&my_drone, 5.0);
    move_drone(&my_drone, 45.0, 10.0);

    display_drone_status(&my_drone);

    descend(&my_drone, 5.0);
    move_drone(&my_drone, 90.0, 5.0);

    display_drone_status(&my_drone);

    descend(&my_drone, 10.0); // Attempt to descend below ground level
    ascend(&my_drone, 15.0);

    display_drone_status(&my_drone);

    return 0;
}