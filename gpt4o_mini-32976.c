//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: complete
#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 5
#define MAX_ROOMS 5

typedef struct {
    char name[30];
    int isCollected;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int itemCount;
    int visited;
} Room;

Room rooms[MAX_ROOMS]; // Total of 5 rooms
int currentRoom = 0;
int treasureFound = 0;

void initializeRooms() {
    // Room 0
    strcpy(rooms[0].description, "You are in a dark, damp cave. There might be treasure nearby.");
    rooms[0].itemCount = 1;
    strcpy(rooms[0].items[0].name, "Shiny Key");
    rooms[0].items[0].isCollected = 0;

    // Room 1
    strcpy(rooms[1].description, "You are in a narrow corridor. The walls are covered with old carvings.");
    rooms[1].itemCount = 1;
    strcpy(rooms[1].items[0].name, "Old Map");
    rooms[1].items[0].isCollected = 0;

    // Room 2
    strcpy(rooms[2].description, "You enter a large hall. There are two exits, one to the north and one to the south.");
    rooms[2].itemCount = 1;
    strcpy(rooms[2].items[0].name, "Ancient Scroll");
    rooms[2].items[0].isCollected = 0;

    // Room 3
    strcpy(rooms[3].description, "You found an empty room that seems to have been used for rituals.");
    rooms[3].itemCount = 0; // No items here

    // Room 4
    strcpy(rooms[4].description, "Congratulations! You found the treasure room!");
    rooms[4].itemCount = 0; // No items here
    treasureFound = 0;
}

void enterRoom() {
    if (treasureFound) {
        printf("\nYou have already found the treasure! You can explore further if you wish.\n");
    } else {
        rooms[currentRoom].visited = 1;
        printf("\n%s\n", rooms[currentRoom].description);
        
        for (int i = 0; i < rooms[currentRoom].itemCount; i++) {
            if (!rooms[currentRoom].items[i].isCollected) {
                printf("You see a %s here. Would you like to collect it? (yes/no) ", rooms[currentRoom].items[i].name);
                char response[4];
                scanf("%3s", response);
                if (strcmp(response, "yes") == 0) {
                    rooms[currentRoom].items[i].isCollected = 1;
                    printf("You picked up the %s!\n", rooms[currentRoom].items[i].name);
                }
            }
        }

        if (currentRoom == 4) {
            treasureFound = 1; // Player found the treasure
            printf("You found the treasure! You've won the game!\n");
            return;
        }
        
        // Simple navigation: move to another room
        printf("Would you like to move to the next room? (yes/no) ");
        char move[4];
        scanf("%3s", move);
        if (strcmp(move, "yes") == 0) {
            if (currentRoom < 4) {
                currentRoom++;
            } else {
                printf("You can't go any further. You're in the last room!\n");
            }
        }
    }

    if (!treasureFound) {
        enterRoom(); // Re-enter room if treasure hasn't been found
    }
}

int main() {
    printf("Welcome to the Dungeon Adventure Game!\n\n");
    initializeRooms();
    
    enterRoom(); // Begin game
    printf("Thank you for playing!\n");
    return 0;
}