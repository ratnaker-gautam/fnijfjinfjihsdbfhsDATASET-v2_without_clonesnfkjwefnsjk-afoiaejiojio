//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of our command
#define MAX_CMD_LEN 50

// Chariot structure
typedef struct {
    int speed;
    int position;
    char name[30];
} Chariot;

// Function prototypes
void initializeChariot(Chariot *chariot, const char *name);
void displayStatus(Chariot chariot);
void moveChariot(Chariot *chariot, int distance);
void accelerateChariot(Chariot *chariot, int increment);
void decelerateChariot(Chariot *chariot, int decrement);
void haltChariot(Chariot *chariot);

int main() {
    Chariot warChariot;
    char command[MAX_CMD_LEN];

    // Initialize the chariot
    initializeChariot(&warChariot, "Knight's Chariot");

    printf("Welcome to the Medieval Chariot Control Simulation!\n");
    printf("Control your chariot with commands: move, accelerate, decelerate, halt, status, and exit.\n");

    while (1) {
        printf("Enter command: ");
        fgets(command, MAX_CMD_LEN, stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character

        if (strcmp(command, "move") == 0) {
            int distance;
            printf("Enter distance to move: ");
            scanf("%d", &distance);
            moveChariot(&warChariot, distance);
            getchar(); // Consume newline character
        } else if (strcmp(command, "accelerate") == 0) {
            int increment;
            printf("Enter speed increment: ");
            scanf("%d", &increment);
            accelerateChariot(&warChariot, increment);
            getchar(); // Consume newline character
        } else if (strcmp(command, "decelerate") == 0) {
            int decrement;
            printf("Enter speed decrement: ");
            scanf("%d", &decrement);
            decelerateChariot(&warChariot, decrement);
            getchar(); // Consume newline character
        } else if (strcmp(command, "halt") == 0) {
            haltChariot(&warChariot);
        } else if (strcmp(command, "status") == 0) {
            displayStatus(warChariot);
        } else if (strcmp(command, "exit") == 0) {
            printf("Farewell, noble charioteer!\n");
            break;
        } else {
            printf("Invalid command! Please try again.\n");
        }
    }

    return 0;
}

void initializeChariot(Chariot *chariot, const char *name) {
    chariot->speed = 0;
    chariot->position = 0;
    strcpy(chariot->name, name);
}

void displayStatus(Chariot chariot) {
    printf("Chariot Name: %s\n", chariot.name);
    printf("Current Speed: %d\n", chariot.speed);
    printf("Current Position: %d\n", chariot.position);
}

void moveChariot(Chariot *chariot, int distance) {
    if (chariot->speed > 0) {
        chariot->position += distance;
        printf("The chariot moves forward %d units!\n", distance);
    } else {
        printf("The chariot is halted! Accelerate your steed first!\n");
    }
}

void accelerateChariot(Chariot *chariot, int increment) {
    chariot->speed += increment;
    printf("The chariot accelerates by %d! Current speed: %d\n", increment, chariot->speed);
}

void decelerateChariot(Chariot *chariot, int decrement) {
    if (chariot->speed - decrement < 0) {
        chariot->speed = 0;
        printf("The chariot comes to a halt!\n");
    } else {
        chariot->speed -= decrement;
        printf("The chariot decelerates by %d! Current speed: %d\n", decrement, chariot->speed);
    }
}

void haltChariot(Chariot *chariot) {
    chariot->speed = 0;
    printf("The chariot is now halted! A noble choice!\n");
}