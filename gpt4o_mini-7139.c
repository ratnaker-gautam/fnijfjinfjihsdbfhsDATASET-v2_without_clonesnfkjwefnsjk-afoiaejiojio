//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 5
#define BUFFER_SIZE 100

typedef struct {
    char name[BUFFER_SIZE];
    char description[BUFFER_SIZE];
    int hasMonster;
} Room;

void initializeRooms(Room rooms[MAX_ROOMS]) {
    strcpy(rooms[0].name, "Entrance Hall");
    strcpy(rooms[0].description, "You stand in a dimly lit hall, shadows dance on the walls.");
    rooms[0].hasMonster = 1;

    strcpy(rooms[1].name, "Haunted Library");
    strcpy(rooms[1].description, "Books fly from the shelves, and whispers echo around you.");
    rooms[1].hasMonster = 0;

    strcpy(rooms[2].name, "Ghostly Kitchen");
    strcpy(rooms[2].description, "The smell of rotten food fills the air. You hear eerie noises.");
    rooms[2].hasMonster = 1;

    strcpy(rooms[3].name, "Creepy Cellar");
    strcpy(rooms[3].description, "You find yourself in a cold, damp cellar. Beware the darkness!");
    rooms[3].hasMonster = 1;

    strcpy(rooms[4].name, "Spooky Attic");
    strcpy(rooms[4].description, "Tattered curtains sway in the draft, and you feel eyes watching you.");
    rooms[4].hasMonster = 0;
}

int main() {
    Room rooms[MAX_ROOMS];
    initializeRooms(rooms);

    srand(time(NULL));
    int currentRoomIndex = 0;
    char choice[BUFFER_SIZE];
    int gameRunning = 1;

    printf("Welcome to the Haunted House Simulator!\n");
    printf("Can you survive the horrors within? Let's find out!\n");

    while (gameRunning) {
        Room currentRoom = rooms[currentRoomIndex];
        printf("\nYou are in the %s\n", currentRoom.name);
        printf("%s\n", currentRoom.description);

        if (currentRoom.hasMonster) {
            printf("A monster appears! You must choose a quick action!\n");
            printf("Do you want to 'run' or 'fight'? ");
            fgets(choice, BUFFER_SIZE, stdin);
            choice[strcspn(choice, "\n")] = 0; // Remove newline character

            if (strcmp(choice, "run") == 0) {
                printf("You flee to safety!\n");
                currentRoomIndex = rand() % MAX_ROOMS; // move to a random room
            } else if (strcmp(choice, "fight") == 0) {
                printf("You bravely confront the monster and defeat it!\n");
                currentRoom.hasMonster = 0; // monster defeated
            } else {
                printf("Invalid choice! The monster catches you!\n");
                gameRunning = 0; // end game
                break;
            }
        } else {
            printf("The room is safe. You can 'explore' or 'leave'. ");
            fgets(choice, BUFFER_SIZE, stdin);
            choice[strcspn(choice, "\n")] = 0;

            if (strcmp(choice, "explore") == 0) {
                printf("You search the corners of the room for secrets. Nothing found.\n");
            } else if (strcmp(choice, "leave") == 0) {
                printf("You move to the next room...\n");
                currentRoomIndex = (currentRoomIndex + 1) % MAX_ROOMS; // cycle to next room
            } else {
                printf("Invalid choice! You stumble and fall into a ghostly trap!\n");
                gameRunning = 0; // end game
                break;
            }
        }
    }

    printf("Game Over! Thanks for playing the Haunted House Simulator!\n");
    return 0;
}