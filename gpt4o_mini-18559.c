//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_FLOORS 10

typedef struct {
    int currentFloor;
} Elevator;

typedef struct {
    char name[20];
    int floorPreference;
} Lover;

void printHeart() {
    printf("\n💖💖💖💖💖💖💖\n");
}

void printDialogue(Lover *lover) {
    if (lover->floorPreference % 2 == 0) {
        printf("%s: You know, sometimes I feel we're like this elevator, going up and down, but always together.\n", lover->name);
    } else {
        printf("%s: Every stop we make together feels like a little piece of heaven.\n", lover->name);
    }
}

void moveElevator(Elevator *elevator, int destination) {
    printf("\nElevator is moving...\n");
    for (int i = elevator->currentFloor; i < destination; i++) {
        sleep(1);
        printf("Going up... Current floor: %d\n", i + 1);
    }
    for (int i = elevator->currentFloor; i > destination; i--) {
        sleep(1);
        printf("Going down... Current floor: %d\n", i - 1);
    }
    elevator->currentFloor = destination;
    printf("Arrived at floor %d!\n", elevator->currentFloor);
}

void declareLove(Lover *lover1, Lover *lover2) {
    printf("\n%s: My heart elevates whenever I'm with you, %s.\n", lover1->name, lover2->name);
    printf("%s: And I feel like we can go to the moon and back, just as long as you're by my side, %s.\n", lover2->name, lover1->name);
}

int main() {
    Elevator elevator = {0}; // Start at ground floor
    Lover alex = {"Alex", 3}; // Alex's preferred floor
    Lover jamie = {"Jamie", 7}; // Jamie's preferred floor
    
    printf("Welcome to the Elevator of Love!\n");
    printf("Your romantic journey begins...\n");

    // First Move: Alex's turn
    moveElevator(&elevator, alex.floorPreference);
    printHeart();
    printDialogue(&alex);
    sleep(2); // Pause for effect
    declareLove(&alex, &jamie);

    // Next Move: Jamie's turn
    moveElevator(&elevator, jamie.floorPreference);
    printHeart();
    printDialogue(&jamie);
    sleep(2); // Pause for effect
    declareLove(&jamie, &alex);

    // Final Move: Back to ground floor
    moveElevator(&elevator, 0);
    printHeart();
    printf("What a journey it has been!\n");
    printf("Together, we've traveled the floors of love!\n");
    
    return 0;
}