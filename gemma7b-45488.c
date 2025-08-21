//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main() {
    srand(time(NULL));
    int choice, floor, room, ghost_num;
    char name[20];

    // Haunted House Simulation

    printf("Welcome to the Haunted House of Von Schnitzel.\n");
    printf("Please enter your name: ");
    scanf("%s", name);

    printf("Would you like to enter the house? (1/0): ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("You have entered the haunted house.\n");
        printf("Please choose a floor: (1-3): ");
        scanf("%d", &floor);

        switch (floor) {
            case 1:
                room = rand() % 3 + 1;
                ghost_num = rand() % 3 + 1;
                printf("You are in room %d. A ghost is in room %d.\n", room, ghost_num);
                break;
            case 2:
                room = rand() % 5 + 1;
                ghost_num = rand() % 5 + 1;
                printf("You are in room %d. A ghost is in room %d.\n", room, ghost_num);
                break;
            case 3:
                room = rand() % 7 + 1;
                ghost_num = rand() % 7 + 1;
                printf("You are in room %d. A ghost is in room %d.\n", room, ghost_num);
                break;
        }

        printf("Do you want to confront the ghost? (1/0): ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("You have confronted the ghost and it has vanished.\n");
        } else {
            printf("You have escaped the haunted house.\n");
        }
    } else {
        printf("You have decided not to enter the haunted house.\n");
    }

    return 0;
}