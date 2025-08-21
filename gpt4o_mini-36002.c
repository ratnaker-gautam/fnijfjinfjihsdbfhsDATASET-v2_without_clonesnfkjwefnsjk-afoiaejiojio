//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PARK_SIZE 10

typedef struct {
    int x;
    int y;
} Vehicle;

void initializeVehicle(Vehicle *v) {
    v->x = PARK_SIZE / 2;
    v->y = PARK_SIZE / 2;
}

void displayPark(Vehicle *v) {
    printf("\n");
    for (int i = 0; i < PARK_SIZE; i++) {
        for (int j = 0; j < PARK_SIZE; j++) {
            if (i == v->y && j == v->x) {
                printf(" 🚗 "); // Vehicle icon
            } else {
                printf(" . "); // Park space
            }
        }
        printf("\n");
    }
}

void moveVehicle(Vehicle *v, char direction) {
    switch (direction) {
        case 'w':
            if (v->y > 0) v->y--;
            break;
        case 's':
            if (v->y < PARK_SIZE - 1) v->y++;
            break;
        case 'a':
            if (v->x > 0) v->x--;
            break;
        case 'd':
            if (v->x < PARK_SIZE - 1) v->x++;
            break;
        default:
            printf("📌 Invalid move. Use 'w', 's', 'a', 'd' to move the vehicle!\n");
    }
}

int main() {
    Vehicle car;
    char command[10];

    initializeVehicle(&car);
    printf("🌼 Welcome to the Happy Park Vehicle Simulator! 🌼\n");
    printf("Controls: \n  'w' to move up\n  's' to move down\n  'a' to move left\n  'd' to move right\n  'q' to quit\n");

    while (1) {
        displayPark(&car);
        printf("Where to go? (use 'w', 's', 'a', 'd', or 'q' to quit): ");
        fgets(command, sizeof(command), stdin);
        
        if (command[0] == 'q') {
            printf("🎉 Thanks for visiting the Happy Park! Bye for now! 🎉\n");
            break;
        }

        moveVehicle(&car, command[0]);
    }

    return 0;
}