//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
} Vehicle;

void initialize_vehicle(Vehicle *vehicle) {
    vehicle->position.x = GRID_SIZE / 2;
    vehicle->position.y = GRID_SIZE / 2;
}

void display_grid(Vehicle *vehicle) {
    printf("\nVehicle Position: (%d, %d)\n", vehicle->position.x, vehicle->position.y);
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == vehicle->position.y && j == vehicle->position.x) {
                printf("[V] ");
            } else {
                printf("[ ] ");
            }
        }
        printf("\n");
    }
}

void move_vehicle(Vehicle *vehicle, char *direction) {
    if (strcmp(direction, "forward") == 0) {
        if (vehicle->position.y > 0) {
            vehicle->position.y--;
        } else {
            printf("Can't move forward, reached the grid boundary!\n");
        }
    } else if (strcmp(direction, "backward") == 0) {
        if (vehicle->position.y < GRID_SIZE - 1) {
            vehicle->position.y++;
        } else {
            printf("Can't move backward, reached the grid boundary!\n");
        }
    } else if (strcmp(direction, "left") == 0) {
        if (vehicle->position.x > 0) {
            vehicle->position.x--;
        } else {
            printf("Can't move left, reached the grid boundary!\n");
        }
    } else if (strcmp(direction, "right") == 0) {
        if (vehicle->position.x < GRID_SIZE - 1) {
            vehicle->position.x++;
        } else {
            printf("Can't move right, reached the grid boundary!\n");
        }
    } else {
        printf("Invalid direction!\n");
    }
}

void print_menu() {
    printf("\nRemote Control Vehicle Menu:\n");
    printf("1. Move Forward\n");
    printf("2. Move Backward\n");
    printf("3. Move Left\n");
    printf("4. Move Right\n");
    printf("5. Exit\n");
}

int main() {
    Vehicle vehicle;
    char command[10];
    int choice;

    initialize_vehicle(&vehicle);
    
    while (1) {
        display_grid(&vehicle);
        print_menu();
        printf("Enter your choice (1-5): ");
        fgets(command, sizeof(command), stdin);
        choice = atoi(command);

        switch (choice) {
            case 1:
                move_vehicle(&vehicle, "forward");
                break;
            case 2:
                move_vehicle(&vehicle, "backward");
                break;
            case 3:
                move_vehicle(&vehicle, "left");
                break;
            case 4:
                move_vehicle(&vehicle, "right");
                break;
            case 5:
                printf("Exiting simulation.\n");
                exit(0);
            default:
                printf("Invalid choice! Please enter a number between 1 and 5.\n");
                break;
        }
    }

    return 0;
}