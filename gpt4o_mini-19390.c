//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 3
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int collected;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

Room rooms[MAX_ROOMS];
int currentRoom;
int score;

void initializeRooms() {
    strcpy(rooms[0].description, "You are in the Ancient Forest. There are mysterious trees all around.");
    strcpy(rooms[0].items[0].name, "Gold Coin");
    rooms[0].items[0].collected = 0;
    strcpy(rooms[0].items[1].name, "Mystic Gem");
    rooms[0].items[1].collected = 0;
    rooms[0].itemCount = 2;

    strcpy(rooms[1].description, "You stand at the Edge of a Dark Cave. You hear echoes.");
    strcpy(rooms[1].items[0].name, "Silver Necklace");
    rooms[1].items[0].collected = 0;
    rooms[1].itemCount = 1;

    strcpy(rooms[2].description, "You are at the Riverside. The water is crystal clear.");
    strcpy(rooms[2].items[0].name, "Ancient Scroll");
    rooms[2].items[0].collected = 0;
    rooms[2].itemCount = 1;

    strcpy(rooms[3].description, "You've entered the Mysterious Cave. It's dark and damp.");
    strcpy(rooms[3].items[0].name, "Magic Wand");
    rooms[3].items[0].collected = 0;
    rooms[3].itemCount = 1;

    strcpy(rooms[4].description, "You've made it to the Castle Gates. The end of your quest!");
    rooms[4].itemCount = 0; // No items in the last room

    currentRoom = 0;
    score = 0;
}

void displayRoom() {
    printf("\n%s\n", rooms[currentRoom].description);
    if (rooms[currentRoom].itemCount > 0) {
        printf("Items available:\n");
        for (int i = 0; i < rooms[currentRoom].itemCount; i++) {
            if (!rooms[currentRoom].items[i].collected) {
                printf(" - %s\n", rooms[currentRoom].items[i].name);
            }
        }
    }
}

void collectItem() {
    for (int i = 0; i < rooms[currentRoom].itemCount; i++) {
        if (!rooms[currentRoom].items[i].collected) {
            printf("You collected a %s!\n", rooms[currentRoom].items[i].name);
            rooms[currentRoom].items[i].collected = 1;
            score++;
            return;
        }
    }
    printf("There are no items to collect in this room.\n");
}

void moveRoom() {
    if (currentRoom < MAX_ROOMS - 1) {
        currentRoom++;
        printf("You move to the next room.\n");
    } else {
        printf("You have reached the end of the quest!\n");
    }
}

void printScore() {
    printf("\nYour current score: %d\n", score);
}

int main() {
    char command[30];

    initializeRooms();

    while (1) {
        displayRoom();
        printf("\nWhat would you like to do? (collect/move/score/exit): ");
        scanf("%s", command);

        if (strcmp(command, "collect") == 0) {
            collectItem();
        } else if (strcmp(command, "move") == 0) {
            moveRoom();
        } else if (strcmp(command, "score") == 0) {
            printScore();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the game. Your final score: %d\n", score);
            break;
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }

    return 0;
}