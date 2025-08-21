//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_VEHICLES 10
#define NAME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    int speed; // Speed in km/h
    int direction; // Direction in degrees (0 to 360)
    int is_moving; // 1 for moving, 0 for stationary
} Vehicle;

void initializeVehicle(Vehicle* v, const char* name) {
    strncpy(v->name, name, NAME_LENGTH);
    v->speed = 0;
    v->direction = 0;
    v->is_moving = 0;
}

void setSpeed(Vehicle* v, int speed) {
    if(speed >= 0 && speed <= 100) {
        v->speed = speed;
        v->is_moving = (speed > 0) ? 1 : 0;
    } else {
        printf("Invalid speed. Please set a speed between 0 and 100 km/h.\n");
    }
}

void setDirection(Vehicle* v, int direction) {
    if(direction >= 0 && direction < 360) {
        v->direction = direction;
    } else {
        printf("Invalid direction. Please set a direction between 0 and 359 degrees.\n");
    }
}

void updateVehicleStatus(Vehicle* v) {
    if(v->is_moving) {
        printf("%s is moving at %d km/h in the direction of %d degrees.\n", v->name, v->speed, v->direction);
    } else {
        printf("%s is stationary.\n", v->name);
    }
}

void listVehicles(Vehicle vehicles[], int count) {
    printf("Active Vehicles:\n");
    for(int i = 0; i < count; i++) {
        printf("Vehicle %d: %s\n", i + 1, vehicles[i].name);
        updateVehicleStatus(&vehicles[i]);
    }
}

int main() {
    Vehicle vehicles[MAX_VEHICLES];
    int count = 0;

    while(count < MAX_VEHICLES) {
        char command[50];
        printf("Enter command (add/list/exit): ");
        if(fgets(command, sizeof(command), stdin) == NULL) {
            break;
        }

        // Remove newline character
        command[strcspn(command, "\n")] = 0;

        if(strcmp(command, "add") == 0) {
            char name[NAME_LENGTH];
            printf("Enter vehicle name: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = 0; // Remove newline
            initializeVehicle(&vehicles[count], name);
            count++;
            printf("Added vehicle: %s\n", name);
        }
        else if(strcmp(command, "list") == 0) {
            listVehicles(vehicles, count);
        }
        else if(strcmp(command, "exit") == 0) {
            break;
        } 
        else {
            printf("Unknown command. Please use 'add', 'list', or 'exit'.\n");
        }

        // Control vehicles
        for (int i = 0; i < count; i++) {
            char action[50];
            printf("Command for %s (speed/direction/stop): ", vehicles[i].name);
            fgets(action, sizeof(action), stdin);
            action[strcspn(action, "\n")] = 0; // Remove newline

            if (strcmp(action, "stop") == 0) {
                setSpeed(&vehicles[i], 0);
            } else {
                int value;
                sscanf(action, "%d", &value);
                if (strstr(action, "speed") != NULL) {
                    setSpeed(&vehicles[i], value);
                } else if (strstr(action, "direction") != NULL) {
                    setDirection(&vehicles[i], value);
                }
            }
        }
        printf("\n");
    }

    printf("Exiting vehicle simulation.\n");
    return 0;
}