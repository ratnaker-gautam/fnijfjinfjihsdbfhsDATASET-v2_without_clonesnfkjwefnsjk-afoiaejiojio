//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_VEHICLES 10
#define COMMAND_LENGTH 100

typedef struct {
    char name[20];
    int speed;
    int position;
} Vehicle;

typedef enum {
    NO_COMMAND,
    MOVE_FORWARD,
    MOVE_BACKWARD,
    SET_SPEED,
    STATUS,
    EXIT
} Command;

void printMenu() {
    printf("\nRemote Control Vehicle Simulation\n");
    printf("Commands:\n");
    printf("1. move <vehicle_name> forward <distance>\n");
    printf("2. move <vehicle_name> backward <distance>\n");
    printf("3. set <vehicle_name> speed <speed>\n");
    printf("4. status <vehicle_name>\n");
    printf("5. exit\n");
}

void initializeVehicle(Vehicle *v, const char *name) {
    strncpy(v->name, name, sizeof(v->name) - 1);
    v->name[sizeof(v->name) - 1] = '\0'; // Ensure null-termination
    v->speed = 0;
    v->position = 0;
}

void moveVehicle(Vehicle *v, int distance) {
    v->position += distance;
    printf("%s moved to position %d\n", v->name, v->position);
}

void setVehicleSpeed(Vehicle *v, int speed) {
    v->speed = speed;
    printf("%s speed set to %d\n", v->name, v->speed);
}

void printStatus(Vehicle *v) {
    printf("Vehicle: %s\n", v->name);
    printf("Speed: %d\n", v->speed);
    printf("Position: %d\n", v->position);
}

Command parseCommand(const char *input, char *vehicleName, int *value) {
    char command[COMMAND_LENGTH];
    sscanf(input, "%s", command);
    
    if (strcmp(command, "move") == 0) {
        char direction[10];
        sscanf(input, "%*s %s %s %d", vehicleName, direction, value);
        if (strcmp(direction, "forward") == 0) {
            return MOVE_FORWARD;
        } else if (strcmp(direction, "backward") == 0) {
            return MOVE_BACKWARD;
        }
    } else if (strcmp(command, "set") == 0) {
        sscanf(input, "%*s %s speed %d", vehicleName, value);
        return SET_SPEED;
    } else if (strcmp(command, "status") == 0) {
        sscanf(input, "%*s %s", vehicleName);
        return STATUS;
    } else if (strcmp(command, "exit") == 0) {
        return EXIT;
    }
    return NO_COMMAND;
}

int main() {
    Vehicle vehicles[MAX_VEHICLES];
    int vehicleCount = 0;
    
    // Initialize vehicles
    char vehicleNames[MAX_VEHICLES][20] = {"Car", "Truck", "Drone", "Boat", "Bike", "Scooter", "Tank", "Robot", "Helicopter", "ATV"};
    for (int i = 0; i < MAX_VEHICLES; i++) {
        initializeVehicle(&vehicles[i], vehicleNames[i]);
        vehicleCount++;
    }

    char input[COMMAND_LENGTH];
    while (1) {
        printMenu();
        printf("Enter command: ");
        fgets(input, COMMAND_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        char vehicleName[20];
        int value = 0;
        Command cmd = parseCommand(input, vehicleName, &value);

        if (cmd == MOVE_FORWARD) {
            for (int i = 0; i < vehicleCount; i++) {
                if (strcmp(vehicles[i].name, vehicleName) == 0) {
                    moveVehicle(&vehicles[i], value);
                    break;
                }
            }
        } else if (cmd == MOVE_BACKWARD) {
            for (int i = 0; i < vehicleCount; i++) {
                if (strcmp(vehicles[i].name, vehicleName) == 0) {
                    moveVehicle(&vehicles[i], -value);
                    break;
                }
            }
        } else if (cmd == SET_SPEED) {
            for (int i = 0; i < vehicleCount; i++) {
                if (strcmp(vehicles[i].name, vehicleName) == 0) {
                    setVehicleSpeed(&vehicles[i], value);
                    break;
                }
            }
        } else if (cmd == STATUS) {
            for (int i = 0; i < vehicleCount; i++) {
                if (strcmp(vehicles[i].name, vehicleName) == 0) {
                    printStatus(&vehicles[i]);
                    break;
                }
            }
        } else if (cmd == EXIT) {
            printf("Exiting the simulation...\n");
            break;
        } else {
            printf("Invalid command! Please try again.\n");
        }
    }

    return 0;
}