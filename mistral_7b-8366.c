//MISTRAL-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>

#define MAX_SPEED 100
#define MIN_SPEED 50

// Vehicle structure
typedef struct {
    int x;
    int y;
    int speed;
    int direction;
} vehicle_t;

// Remote control structure
typedef struct {
    int forward;
    int reverse;
    int left;
    int right;
} remote_t;

// Function prototypes
void control_vehicle(vehicle_t* vehicle, remote_t* remote);
void print_vehicle(vehicle_t vehicle);

int main(void) {
    // Initialization
    vehicle_t my_vehicle = {.x = 0, .y = 0, .speed = 0, .direction = 0};
    remote_t my_remote = {.forward = 0, .reverse = 0, .left = 0, .right = 0};

    signal(SIGINT, SIG_IGN); // Ignore Ctrl+C

    while (1) {
        // Get remote control input
        control_vehicle(&my_vehicle, &my_remote);

        // Print vehicle position
        printf("\033[2J"); // Clear terminal
        print_vehicle(my_vehicle);

        // Sleep for a random time between 50ms and 100ms
        usleep(rand() % 51 + 50);
    }

    return EXIT_SUCCESS;
}

void control_vehicle(vehicle_t* vehicle, remote_t* remote) {
    if (remote->forward) {
        vehicle->speed = MAX_SPEED;
        if (vehicle->direction != 3) // 0: north, 1: east, 2: south, 3: west
            vehicle->direction = (vehicle->direction + 1) % 4;
    } else if (remote->reverse) {
        vehicle->speed = MAX_SPEED;
        vehicle->direction = (vehicle->direction + 3) % 4;
    } else if (remote->left) {
        vehicle->speed = MIN_SPEED;
        vehicle->direction--;
        if (vehicle->direction < 0)
            vehicle->direction = 3;
    } else if (remote->right) {
        vehicle->speed = MIN_SPEED;
        vehicle->direction++;
        if (vehicle->direction > 3)
            vehicle->direction = 0;
    } else {
        vehicle->speed = 0;
    }
}

void print_vehicle(vehicle_t vehicle) {
    const char* directions[] = {"North", "East", "South", "West"};

    printf("X: %d, Y: %d, Speed: %d, Direction: %s\n", vehicle.x, vehicle.y, vehicle.speed, directions[vehicle.direction]);
}