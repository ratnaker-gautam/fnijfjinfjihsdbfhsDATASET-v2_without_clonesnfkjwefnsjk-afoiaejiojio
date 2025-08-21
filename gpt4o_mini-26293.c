//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_VEHICLES 10

typedef enum {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    STOP
} Direction;

typedef struct {
    int id;
    char name[20];
    float x;
    float y;
    Direction direction;
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];
int vehicle_count = 0;

void initialize_vehicle(int id, const char *name) {
    vehicles[id].id = id;
    strncpy(vehicles[id].name, name, sizeof(vehicles[id].name) - 1);
    vehicles[id].x = 0.0;
    vehicles[id].y = 0.0;
    vehicles[id].direction = STOP;
}

void update_position(Vehicle *vehicle) {
    switch(vehicle->direction) {
        case FORWARD:
            vehicle->y += 1.0;
            break;
        case BACKWARD:
            vehicle->y -= 1.0;
            break;
        case LEFT:
            vehicle->x -= 1.0;
            break;
        case RIGHT:
            vehicle->x += 1.0;
            break;
        case STOP:
            // Do nothing
            break;
    }
}

void change_direction(Vehicle *vehicle, Direction new_direction) {
    vehicle->direction = new_direction;
}

void print_status(Vehicle *vehicle) {
    printf("Vehicle %d (%s): Position (%.2f, %.2f), Direction: %d\n",
           vehicle->id, vehicle->name, vehicle->x, vehicle->y, vehicle->direction);
}

void command_vehicle(int id, Direction command) {
    if (id >= 0 && id < vehicle_count) {
        change_direction(&vehicles[id], command);
        update_position(&vehicles[id]);
        print_status(&vehicles[id]);
    } else {
        printf("Invalid vehicle ID!\n");
    }
}

void display_fleet() {
    printf("Current fleet status:\n");
    for (int i = 0; i < vehicle_count; i++) {
        print_status(&vehicles[i]);
    }
}

int main() {
    printf("Welcome to the Remote Control Vehicle Simulation!\n");

    initialize_vehicle(0, "Racer");
    initialize_vehicle(1, "Dumper");
    initialize_vehicle(2, "Cruiser");
    vehicle_count = 3;

    while (1) {
        int id, command;
        printf("\nEnter vehicle ID (0 to %d) and command (0: FORWARD, 1: BACKWARD, 2: LEFT, 3: RIGHT, 4: STOP) or -1 to exit: ",
               vehicle_count - 1);
        scanf("%d", &id);

        if (id == -1) {
            break;
        }

        printf("Enter command: ");
        scanf("%d", &command);

        if (command < 0 || command > 4) {
            printf("Invalid command!\n");
        } else {
            command_vehicle(id, (Direction)command);
        }

        display_fleet();
        sleep(1); // Simulate a delay for next cycle
    }

    printf("Exiting simulation. Thank you!\n");
    return 0;
}