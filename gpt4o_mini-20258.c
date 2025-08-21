//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 3
#define NAME_LEN 50
#define ITEM_LEN 20

typedef struct {
    char name[ITEM_LEN];
    int isFound;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

Room rooms[MAX_ROOMS];
char playerName[NAME_LEN];
int currentRoomIdx = 0;
int hasAmulet = 0;

void initializeRooms() {
    strcpy(rooms[0].description, "You are in a dimly lit cave. An eerie silence surrounds you.");
    rooms[0].itemCount = 1;
    strcpy(rooms[0].items[0].name, "Mysterious Stone");
    rooms[0].items[0].isFound = 0;

    strcpy(rooms[1].description, "You find yourself in a vibrant forest filled with magical creatures.");
    rooms[1].itemCount = 2;
    strcpy(rooms[1].items[0].name, "Healing Herb");
    rooms[1].items[0].isFound = 0;
    strcpy(rooms[1].items[1].name, "Enchanted Amulet");
    rooms[1].items[1].isFound = 0;

    strcpy(rooms[2].description, "You are standing before a treacherous chasm.");
    rooms[2].itemCount = 0;

    strcpy(rooms[3].description, "You wander into a mysterious library filled with ancient tomes.");
    rooms[3].itemCount = 1;
    strcpy(rooms[3].items[0].name, "Ancient Scroll");
    rooms[3].items[0].isFound = 0;

    strcpy(rooms[4].description, "You enter a dark dungeon, where shadows lurk.");
    rooms[4].itemCount = 0;
}

void printCurrentRoom() {
    printf("\nCurrent Room: \n");
    printf("%s\n", rooms[currentRoomIdx].description);

    if (rooms[currentRoomIdx].itemCount > 0) {
        printf("You see the following items:\n");
        for (int i = 0; i < rooms[currentRoomIdx].itemCount; i++) {
            if (!rooms[currentRoomIdx].items[i].isFound) {
                printf("- %s\n", rooms[currentRoomIdx].items[i].name);
            }
        }
    }
}

void findItem() {
    for (int i = 0; i < rooms[currentRoomIdx].itemCount; i++) {
        if (!rooms[currentRoomIdx].items[i].isFound) {
            rooms[currentRoomIdx].items[i].isFound = 1;
            printf("You found: %s!\n", rooms[currentRoomIdx].items[i].name);
            if (strcmp(rooms[currentRoomIdx].items[i].name, "Enchanted Amulet") == 0) {
                hasAmulet = 1;
            }
            return;
        }
    }
    printf("There are no items to find here.\n");
}

void moveRoom(int direction) {
    if (direction < 0 || direction >= MAX_ROOMS) {
        printf("You can't go that way!\n");
        return;
    }

    currentRoomIdx = direction;
    printf("You moved to the next room...\n");
}

void playGame() {
    char command[20];
    int gameActive = 1;

    while (gameActive) {
        printCurrentRoom();
        printf("What would you like to do? (find item / move [room number] / exit)\n");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "find item") == 0) {
            findItem();
        } else if (strncmp(command, "move", 4) == 0) {
            int roomNum = atoi(&command[5]);
            moveRoom(roomNum);
        } else if (strcmp(command, "exit") == 0) {
            printf("Thank you for playing!\n");
            gameActive = 0;
        } else {
            printf("Command not recognized. Please try again.\n");
        }

        if (hasAmulet) {
            printf("Congratulations, %s! You have found the Enchanted Amulet! You win!\n", playerName);
            gameActive = 0;
        }
    }
}

int main() {
    printf("Welcome to the Quest for the Enchanted Amulet!\n");
    printf("Please enter your name: ");
    fgets(playerName, sizeof(playerName), stdin);
    playerName[strcspn(playerName, "\n")] = 0; // Remove newline character

    initializeRooms();
    playGame();

    return 0;
}