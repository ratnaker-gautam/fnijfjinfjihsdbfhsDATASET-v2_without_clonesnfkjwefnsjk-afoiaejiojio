//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOM 100
#define MAX_NAMESIZE 10

struct Room {
    char name[MAX_NAMESIZE];
    int x, y;
};

struct Player {
    char name[MAX_NAMESIZE];
    int x, y;
};

struct Direction {
    char name[MAX_NAMESIZE];
    int dx, dy;
};

struct Room rooms[MAX_ROOM];
struct Player player;
struct Direction directions[4] = {{ "north", 0, -1 }, { "south", 0, 1 }, { "east", 1, 0 }, { "west", -1, 0 }};

int main() {
    int choice;
    int i;

    printf("Welcome to the Text-Based Adventure Game!\n");

    // Initialize player and rooms
    strcpy(player.name, "Player");
    for (i = 0; i < MAX_ROOM; i++) {
        rooms[i].name[0] = 'R';
        rooms[i].x = i;
        rooms[i].y = 0;
    }

    // Main game loop
    while (1) {
        printf("What would you like to do?\n");
        printf("1. Move\n");
        printf("2. Look around\n");
        printf("3. Interact\n");
        printf("4. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Move player
        if (choice == 1) {
            printf("You can move in the following directions:\n");
            for (i = 0; i < 4; i++) {
                printf("%s: %d, %d\n", directions[i].name, directions[i].dx, directions[i].dy);
            }
            printf("Enter the direction you want to move: ");
            scanf("%s", player.name);

            // Move player
            for (i = 0; i < 4; i++) {
                if (strcmp(player.name, directions[i].name) == 0) {
                    player.x += directions[i].dx;
                    player.y += directions[i].dy;
                    break;
                }
            }
        }

        // Look around
        if (choice == 2) {
            printf("You are in room %d (%s).\n", player.x, rooms[player.x].name);

            // Print all rooms
            for (i = 0; i < MAX_ROOM; i++) {
                if (i == player.x) {
                    printf("| ");
                } else {
                    printf("  ");
                }
                printf("%s ", rooms[i].name);
            }
            printf("|\n");
        }

        // Interact
        if (choice == 3) {
            printf("What would you like to interact with?\n");
            printf("1. Door\n");
            printf("2. Item\n");
            printf("3. NPC\n");
            printf("Enter your choice: ");
            scanf("%d", &choice);

            // Interact with object
            switch (choice) {
                case 1:
                    printf("You open the door.\n");
                    break;
                case 2:
                    printf("You pick up the item.\n");
                    break;
                case 3:
                    printf("You talk to the NPC.\n");
                    break;
            }
        }

        // Quit game
        if (choice == 4) {
            printf("Goodbye!\n");
            break;
        }
    }

    return 0;
}