//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_VEHICLES 10
#define NAME_LEN 20

typedef struct {
    char name[NAME_LEN];
    int position;
    int speed;
    int direction; // 0: stop, 1: forward, -1: backward
} Vehicle;

typedef struct {
    Vehicle vehicles[MAX_VEHICLES];
    int count;
} Fleet;

void initFleet(Fleet *fleet) {
    fleet->count = 0;
}

void addVehicle(Fleet *fleet, const char *name) {
    if (fleet->count < MAX_VEHICLES) {
        strncpy(fleet->vehicles[fleet->count].name, name, NAME_LEN);
        fleet->vehicles[fleet->count].position = 0;
        fleet->vehicles[fleet->count].speed = 0;
        fleet->vehicles[fleet->count].direction = 0;
        fleet->count++;
    } else {
        printf("Fleet is full! Cannot add more vehicles.\n");
    }
}

void setSpeed(Vehicle *v, int speed) {
    v->speed = speed;
    if (speed > 0) {
        v->direction = 1;
    } else if (speed < 0) {
        v->direction = -1;
    } else {
        v->direction = 0;
    }
}

void commandVehicles(Fleet *fleet) {
    char command[50];
    while (1) {
        printf("\nEnter command (e.g., 'name speed' or 'exit'): ");
        fgets(command, sizeof(command), stdin);

        if (strncmp(command, "exit", 4) == 0) {
            break;
        }

        char name[NAME_LEN];
        int speed;
        sscanf(command, "%s %d", name, &speed);

        int found = 0;
        for (int i = 0; i < fleet->count; i++) {
            if (strcmp(fleet->vehicles[i].name, name) == 0) {
                setSpeed(&fleet->vehicles[i], speed);
                found = 1;
                printf("Changed speed of %s to %d\n", fleet->vehicles[i].name, speed);
                break;
            }
        }
        if (!found) {
            printf("Vehicle %s not found.\n", name);
        }
    }
}

void updatePositions(Fleet *fleet) {
    for (int i = 0; i < fleet->count; i++) {
        if (fleet->vehicles[i].direction != 0) {
            fleet->vehicles[i].position += fleet->vehicles[i].speed * fleet->vehicles[i].direction;
            printf("%s moved to position %d\n", fleet->vehicles[i].name, fleet->vehicles[i].position);
        }
    }
}

void displayFleet(Fleet *fleet) {
    printf("\nFleet Status:\n");
    for (int i = 0; i < fleet->count; i++) {
        Vehicle v = fleet->vehicles[i];
        printf("Name: %s, Position: %d, Speed: %d, Direction: %d\n", 
               v.name, v.position, v.speed, v.direction);
    }
}

int main() {
    Fleet fleet;
    initFleet(&fleet);
    
    addVehicle(&fleet, "Car1");
    addVehicle(&fleet, "Car2");
    addVehicle(&fleet, "Truck1");

    char goOn;
    do {
        commandVehicles(&fleet);
        updatePositions(&fleet);
        displayFleet(&fleet);
        printf("Continue? (y/n): ");
        scanf(" %c", &goOn);
        while(getchar() != '\n'); // Clear input buffer
    } while (goOn == 'y');

    return 0;
}