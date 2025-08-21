//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <stdbool.h>

#define MAX_VEHICLES 5
#define NAME_LENGTH 30
#define MAX_DISTANCE 100

typedef struct {
    char name[NAME_LENGTH];
    int distanceCovered;
    bool isActive;
} Vehicle;

void initializeVehicle(Vehicle *v, const char *name) {
    strncpy(v->name, name, NAME_LENGTH);
    v->distanceCovered = 0;
    v->isActive = true;
}

void moveVehicle(Vehicle *v) {
    if (v->isActive) {
        int move = rand() % 10 + 1; // Move between 1 and 10 units
        v->distanceCovered += move;
        if (v->distanceCovered > MAX_DISTANCE) {
            v->distanceCovered = MAX_DISTANCE; // Cap the distance
        }
        printf("Romantic %s glided forward gracefully, covering %d units.\n",
               v->name, move);
    }
}

void displayStatus(Vehicle *v) {
    printf("Status of %s: Covered Distance: %d units\n",
           v->name, v->distanceCovered);
}

void stopVehicle(Vehicle *v) {
    v->isActive = false;
    printf("%s has come to a gentle stop, as if basking in the warmth of love.\n", v->name);
}

void resetVehicle(Vehicle *v) {
    v->distanceCovered = 0;
    v->isActive = true;
    printf("Ah, %s has been revived! Ready to race again through the blossoming field.\n", v->name);
}

void processInput(Vehicle *v) {
    char input;
    printf("Press 'm' to move, 's' to stop, 'r' to reset, or 'q' to quit: ");
    while ((input = getchar()) != 'q') {
        getchar(); // To consume newline
        switch (input) {
            case 'm':
                moveVehicle(v);
                displayStatus(v);
                break;
            case 's':
                stopVehicle(v);
                break;
            case 'r':
                resetVehicle(v);
                break;
            default:
                printf("Let your heart guide your choices, dear friend!\n");
        }
        printf("Press 'm' to move, 's' to stop, 'r' to reset, or 'q' to quit: ");
    }
}

int main() {
    srand(time(NULL));  // Seeding random number generator
    Vehicle vehicles[MAX_VEHICLES];

    // Romantic array of vehicle names
    const char *names[MAX_VEHICLES] = {
        "Lover's Dream",
        "Buttercup Racer",
        "Sweetheart Flyer",
        "Passionate Pursuer",
        "Charming Wanderer"
    };

    for (int i = 0; i < MAX_VEHICLES; i++) {
        initializeVehicle(&vehicles[i], names[i]);
    }

    int chosenVehicleIndex;
    printf("Select the vehicle you wish to control (0-%d): ", MAX_VEHICLES - 1);
    scanf("%d", &chosenVehicleIndex);
    getchar(); // To consume newline

    if (chosenVehicleIndex < 0 || chosenVehicleIndex >= MAX_VEHICLES) {
        printf("Oh, the choice is beyond reach! Please select a valid vehicle.\n");
        return 1;
    }

    Vehicle *chosenVehicle = &vehicles[chosenVehicleIndex];
    printf("You've chosen: %s. Let the adventure of love commence!\n", chosenVehicle->name);
    
    processInput(chosenVehicle);

    printf("As the sun sets, we cherish the moments spent with %s. Farewell, dear friend!\n", chosenVehicle->name);
    return 0;
}