//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROOM_COUNT 5

typedef struct {
    char *description;
    char *item;
    char *enemy;
} Room;

void initRooms(Room rooms[]) {
    rooms[0].description = "You enter a dimly lit hallway. Shadows flicker on the walls.";
    rooms[0].item = "old key";
    rooms[0].enemy = "ghost";

    rooms[1].description = "A dusty library filled with cobwebs. The smell of old books lingers.";
    rooms[1].item = "ancient book";
    rooms[1].enemy = "skeletal remains";

    rooms[2].description = "You find yourself in a grand but decrepit ballroom. A chandelier sways ominously.";
    rooms[2].item = "cursed necklace";
    rooms[2].enemy = "vampire";

    rooms[3].description = "A narrow staircase spirals down into darkness. You hear whispers.";
    rooms[3].item = "crystal ball";
    rooms[3].enemy = "mummy";

    rooms[4].description = "The final room is a cold crypt. An eerie silence surrounds you.";
    rooms[4].item = "golden amulet";
    rooms[4].enemy = "demon";
}

void enterRoom(Room room) {
    printf("\n--- Entering Room ---\n");
    printf("%s\n", room.description);
    printf("You see a(n) %s here.\n", room.item);
    printf("Watch out! A %s appears!\n", room.enemy);
}

int main() {
    Room rooms[ROOM_COUNT];
    int currentRoom = 0;
    char choice[10];

    srand(time(NULL));
    initRooms(rooms);

    printf("Welcome to the Haunted House Simulator!\n");
    printf("You will explore various rooms filled with items and enemies.\n");

    while (1) {
        enterRoom(rooms[currentRoom]);

        printf("Do you want to (explore) the room further, (move) to another room, or (exit)? ");
        fgets(choice, sizeof(choice), stdin);
        choice[strcspn(choice, "\n")] = 0; // Remove the newline character

        if (strcmp(choice, "exit") == 0) {
            printf("Thanks for playing! You escaped the haunted house.\n");
            break;
        } else if (strcmp(choice, "explore") == 0) {
            printf("You explore the room further and find a mysterious chest!\n");
            printf("It's locked, but you can use the old key to open it.\n");
            printf("Do you want to open it? (yes/no) ");
            fgets(choice, sizeof(choice), stdin);
            choice[strcspn(choice, "\n")] = 0;

            if (strcmp(choice, "yes") == 0) {
                printf("You open the chest and find a magical potion that grants you immunity from the next encounter!\n");
            } else {
                printf("You decide to leave the chest unopened...\n");
            }

        } else if (strcmp(choice, "move") == 0) {
            currentRoom = (currentRoom + 1) % ROOM_COUNT;
            printf("You move to the next room.\n");
        } else {
            printf("Invalid choice. Please type 'explore', 'move', or 'exit'.\n");
        }

        // Randomly determine if you encounter a ghostly figure
        if (rand() % 2 == 0) {
            printf("A ghostly figure suddenly appears before you! You feel a chill run down your spine.\n");
        }
    }

    return 0;
}