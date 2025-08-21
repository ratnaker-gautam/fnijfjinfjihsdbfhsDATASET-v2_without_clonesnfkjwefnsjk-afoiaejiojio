//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

void main() {
    int choice, room = 1;
    char name[20];

    printf("Please enter your name: ");
    scanf("%s", name);

    printf("Welcome, %s, to the Mysterious Mansion.\n", name);

    while (room != 5) {
        switch (room) {
            case 1:
                printf("You are in the grand hall.\n");
                printf("There is a portrait of a mysterious figure on the wall.\n");
                printf("You see two doors, one on the north and one on the south.\n");
                printf("What do you want to do? (N/S): ");
                scanf("%d", &choice);

                if (choice == 1) {
                    room = 2;
                } else if (choice == 2) {
                    room = 3;
                } else {
                    printf("Invalid input.\n");
                }
                break;

            case 2:
                printf("You are in the library.\n");
                printf("There are many books on the shelves.\n");
                printf("You see a door on the east and a window on the west.\n");
                printf("What do you want to do? (E/W): ");
                scanf("%d", &choice);

                if (choice == 1) {
                    room = 4;
                } else if (choice == 2) {
                    printf("You opened the window and the wind blew your hair out.\n");
                } else {
                    printf("Invalid input.\n");
                }
                break;

            case 3:
                printf("You are in the dining hall.\n");
                printf("There is a table with food and drinks.\n");
                printf("You see a door on the north and a window on the south.\n");
                printf("What do you want to do? (N/S): ");
                scanf("%d", &choice);

                if (choice == 1) {
                    room = 1;
                } else if (choice == 2) {
                    printf("You opened the window and the wind blew your hair out.\n");
                } else {
                    printf("Invalid input.\n");
                }
                break;

            case 4:
                printf("You are in the secret room.\n");
                printf("There is a treasure chest in the center of the room.\n");
                printf("You see a door on the east and a window on the west.\n");
                printf("What do you want to do? (E/W): ");
                scanf("%d", &choice);

                if (choice == 1) {
                    room = 2;
                } else if (choice == 2) {
                    printf("You opened the window and the wind blew your hair out.\n");
                } else {
                    printf("Invalid input.\n");
                }
                break;

            case 5:
                printf("You have escaped the mysterious mansion.\n");
                break;
        }
    }

    return 0;
}