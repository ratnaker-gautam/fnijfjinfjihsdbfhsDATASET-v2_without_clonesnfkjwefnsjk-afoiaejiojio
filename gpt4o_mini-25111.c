//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_EXITS 4
#define MAX_ITEMS 5

typedef struct {
    int id;
    char description[256];
    char exitDescriptions[MAX_EXITS][256];
    int exits[MAX_EXITS];
    char items[MAX_ITEMS][50];
    int itemCount;
} Room;

Room rooms[MAX_ROOMS];
int currentRoom = 0;
int gameOver = 0;

void initRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].id = i;
        rooms[i].itemCount = 0;

        snprintf(rooms[i].description, sizeof(rooms[i].description), "You are in room %d.", i);

        for (int j = 0; j < MAX_EXITS; j++) {
            if (i + j < MAX_ROOMS) {
                rooms[i].exits[j] = i + 1; // next room is the exit for simplicity
                snprintf(rooms[i].exitDescriptions[j], sizeof(rooms[i].exitDescriptions[j]), "There is a door to room %d.", rooms[i].exits[j]);
            } else {
                rooms[i].exits[j] = -1; // no more exits
                snprintf(rooms[i].exitDescriptions[j], sizeof(rooms[i].exitDescriptions[j]), "There is no door in this direction.");
            }
        }
    }

    // Adding specific items
    strcpy(rooms[0].items[rooms[0].itemCount++], "Key");
    strcpy(rooms[1].items[rooms[1].itemCount++], "Book");
}

void displayRoom() {
    printf("\n%s\n", rooms[currentRoom].description);
    for (int i = 0; i < MAX_EXITS; i++) {
        printf("%s\n", rooms[currentRoom].exitDescriptions[i]);
    }
    if (rooms[currentRoom].itemCount > 0) {
        printf("You see: ");
        for (int i = 0; i < rooms[currentRoom].itemCount; i++) {
            printf("%s ", rooms[currentRoom].items[i]);
        }
        printf("\n");
    }
}

void processInput(char *input) {
    if (strcmp(input, "exit") == 0) {
        gameOver = 1;
    } else if (strcmp(input, "explore") == 0) {
        printf("You delve deeper into your mind, searching for answers...\n");
        // Random event in the mind
        if (rand() % 2 == 0) {
            printf("You stumble upon an old memory...\n");
            strcpy(rooms[2].items[rooms[2].itemCount++], "Memory Fragment");
        } else {
            printf("You find nothing but echoes of silence.\n");
        }
    } else {
        int roomIndex = atoi(input);
        if (roomIndex >= 0 && roomIndex < MAX_ROOMS && rooms[currentRoom].exits[roomIndex] != -1) {
            currentRoom = rooms[currentRoom].exits[roomIndex];
        } else {
            printf("That's not a valid exit.\n");
        }
    }
}

int main() {
    char input[50];
    initRooms();
    printf("Welcome to Echoes of the Mind!\n");

    while (!gameOver) {
        displayRoom();
        printf("What will you do? (type 'exit' to quit or 'explore' to search your surroundings)\n");
        printf("> ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character
        processInput(input);
    }

    printf("Thank you for exploring the echoes of your mind! Goodbye!\n");
    return 0;
}