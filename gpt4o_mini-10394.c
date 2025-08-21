//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 5
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    char description[256];
    int encounter;  // 0 = none, 1 = ghost, 2 = monster
} Room;

void initializeRooms(Room rooms[]) {
    strncpy(rooms[0].name, "Entrance Hall", NAME_LENGTH);
    strncpy(rooms[0].description, "The grand entrance hall is decorated with cobwebs and eerie portraits. A chill runs down your spine.", 256);
    rooms[0].encounter = 0;

    strncpy(rooms[1].name, "Library", NAME_LENGTH);
    strncpy(rooms[1].description, "Dusty books and shadows fill the library. You hear a whisper in the corner.", 256);
    rooms[1].encounter = 1;

    strncpy(rooms[2].name, "Kitchen", NAME_LENGTH);
    strncpy(rooms[2].description, "The kitchen is cold, with stale food scattered about. A knife clatters ominously.", 256);
    rooms[2].encounter = 2;

    strncpy(rooms[3].name, "Basement", NAME_LENGTH);
    strncpy(rooms[3].description, "The basement is dark and damp. You feel something watching you.", 256);
    rooms[3].encounter = 1;

    strncpy(rooms[4].name, "Attic", NAME_LENGTH);
    strncpy(rooms[4].description, "The attic is filled with old furniture and broken things. The floor creaks underfoot.", 256);
    rooms[4].encounter = 2;
}

void displayRoom(Room room) {
    printf("You've entered: %s\n", room.name);
    printf("%s\n", room.description);
    
    if (room.encounter == 0) {
        printf("Nothing seems to be here...\n");
    } else if (room.encounter == 1) {
        printf("A ghost appears! What will you do? (1: Run, 2: Talk, 3: Ignore)\n");
    } else if (room.encounter == 2) {
        printf("A monster lurks in the shadows! What will you do? (1: Fight, 2: Run, 3: Hide)\n");
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    char playerName[NAME_LENGTH];
    int choice, roomIndex;

    srand(time(NULL));
    initializeRooms(rooms);

    printf("Welcome to the Haunted House Simulator!\n");
    printf("Enter your name: ");
    scanf("%s", playerName);
    
    for (roomIndex = 0; roomIndex < MAX_ROOMS; roomIndex++) {
        printf("\n[%s's turn] Enter room %d: %s (Press Enter to continue...)\n", playerName, roomIndex + 1, rooms[roomIndex].name);
        getchar(); // To consume the leftover newline character
        getchar(); // Wait for the player to press Enter

        displayRoom(rooms[roomIndex]);

        if (rooms[roomIndex].encounter != 0) {
            scanf("%d", &choice);

            switch (rooms[roomIndex].encounter) {
                case 1: // Encounter with ghost
                    switch (choice) {
                        case 1:
                            printf("You ran away in fear! Goodbye, brave soul...\n");
                            return 0;
                        case 2:
                            printf("You attempt to talk, and the ghost vanishes! You feel a sense of peace.\n");
                            break;
                        case 3:
                            printf("You ignored the ghost and it became angry! It screams and you flee!\n");
                            return 0;
                        default:
                            printf("Invalid choice! The ghost gets upset and you run away!\n");
                            return 0;
                    }
                    break;
                case 2: // Encounter with monster
                    switch (choice) {
                        case 1:
                            printf("You bravely fight the monster, but it overpowers you. You succumb to the darkness.\n");
                            return 0;
                        case 2:
                            printf("You run for your life and escape to safety! You are safe... for now.\n");
                            break;
                        case 3:
                            printf("You hide behind furniture and the monster loses interest. You breathe a sigh of relief.\n");
                            break;
                        default:
                            printf("Invalid choice! The monster found you and it's all over!\n");
                            return 0;
                    }
                    break;
                default:
                    break;
            }
        }
    }

    printf("You've explored the haunted house. Do you dare to come again, %s?\n", playerName);
    return 0;
}