//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_SPEED 100
#define MIN_SPEED 0
#define MAX_NAME_LENGTH 30
#define MAX_VEHICLES 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int speed;
    int x;
    int y;
} Vehicle;

void initializeVehicle(Vehicle* v, const char* name) {
    strncpy(v->name, name, MAX_NAME_LENGTH - 1);
    v->name[MAX_NAME_LENGTH - 1] = '\0';
    v->speed = MIN_SPEED;
    v->x = 0;
    v->y = 0;
}

void printVehicleStatus(Vehicle* v) {
    printf("Vehicle Name: %s\n", v->name);
    printf("Current Speed: %d\n", v->speed);
    printf("Current Position: (%d, %d)\n", v->x, v->y);
}

void accelerate(Vehicle* v) {
    if (v->speed < MAX_SPEED) {
        v->speed += 10;
    }
}

void decelerate(Vehicle* v) {
    if (v->speed > MIN_SPEED) {
        v->speed -= 10;
    }
}

void moveForward(Vehicle* v) {
    v->y += v->speed;
}

void moveBackward(Vehicle* v) {
    v->y -= v->speed;
}

void turnLeft(Vehicle* v) {
    v->x -= v->speed;
}

void turnRight(Vehicle* v) {
    v->x += v->speed;
}

void displayMenu() {
    printf("\nRemote Control Vehicle Simulation:\n");
    printf("1. Accelerate\n");
    printf("2. Decelerate\n");
    printf("3. Move Forward\n");
    printf("4. Move Backward\n");
    printf("5. Turn Left\n");
    printf("6. Turn Right\n");
    printf("7. Display Status\n");
    printf("8. Exit\n");
}

int main() {
    Vehicle vehicles[MAX_VEHICLES];
    int vehicleCount = 0;
    char userInput[10];

    // Initialize sample vehicles
    initializeVehicle(&vehicles[vehicleCount++], "Rover");
    initializeVehicle(&vehicles[vehicleCount++], "Chariot");
    initializeVehicle(&vehicles[vehicleCount++], "Flyer");

    int chosenVehicle = -1;

    while (true) {
        printf("Select a vehicle (0-%d): ", vehicleCount - 1);
        fgets(userInput, sizeof(userInput), stdin);
        chosenVehicle = atoi(userInput);

        if (chosenVehicle < 0 || chosenVehicle >= vehicleCount) {
            printf("Invalid vehicle selection. Try again.\n");
            continue;
        }

        while (true) {
            displayMenu();
            printf("Select an action: ");
            fgets(userInput, sizeof(userInput), stdin);
            int action = atoi(userInput);

            switch (action) {
                case 1:
                    accelerate(&vehicles[chosenVehicle]);
                    break;
                case 2:
                    decelerate(&vehicles[chosenVehicle]);
                    break;
                case 3:
                    moveForward(&vehicles[chosenVehicle]);
                    break;
                case 4:
                    moveBackward(&vehicles[chosenVehicle]);
                    break;
                case 5:
                    turnLeft(&vehicles[chosenVehicle]);
                    break;
                case 6:
                    turnRight(&vehicles[chosenVehicle]);
                    break;
                case 7:
                    printVehicleStatus(&vehicles[chosenVehicle]);
                    break;
                case 8:
                    printf("Exiting...\n");
                    exit(0);
                default:
                    printf("Invalid action. Try again.\n");
            }
        }
    }

    return 0; // Should never reach here
}