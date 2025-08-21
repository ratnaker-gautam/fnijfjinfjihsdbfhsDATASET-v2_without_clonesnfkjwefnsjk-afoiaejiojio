//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROOMSIZE 50

typedef struct {
    char name[ROOMSIZE];
    char description[100];
    int numExits;
    int exits[4];
} Room;

Room rooms[10];

int currentRoom = 0;

void initRooms() {
    for (int i = 0; i < 10; i++) {
        sprintf(rooms[i].name, "Room %d", i);
        sprintf(rooms[i].description, "This is room %d.", i);
        rooms[i].numExits = rand() % 4;
        for (int j = 0; j < rooms[i].numExits; j++) {
            rooms[i].exits[j] = rand() % 10;
        }
    }
}

void printRoom() {
    printf("%s\n", rooms[currentRoom].name);
    printf("%s\n", rooms[currentRoom].description);
    printf("Exits: ");
    for (int i = 0; i < rooms[currentRoom].numExits; i++) {
        printf("%d ", rooms[currentRoom].exits[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    initRooms();
    printRoom();

    char input[10];
    while (1) {
        printf("> ");
        scanf("%s", input);
        if (strcmp(input, "quit") == 0) {
            break;
        } else if (strcmp(input, "n") == 0 || strcmp(input, "north") == 0) {
            currentRoom = rooms[currentRoom].exits[0];
            printRoom();
        } else if (strcmp(input, "e") == 0 || strcmp(input, "east") == 0) {
            currentRoom = rooms[currentRoom].exits[1];
            printRoom();
        } else if (strcmp(input, "s") == 0 || strcmp(input, "south") == 0) {
            currentRoom = rooms[currentRoom].exits[2];
            printRoom();
        } else if (strcmp(input, "w") == 0 || strcmp(input, "west") == 0) {
            currentRoom = rooms[currentRoom].exits[3];
            printRoom();
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}