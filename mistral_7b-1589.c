//MISTRAL-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    char description[100];
    char exits[4][10];
} Room;

Room rooms[5] = {
    {"Room 1", "You are in a small room with a door to the east.", {"east", ""}},
    {"Room 2", "You are in a dark room with a door to the south.", {"", "west"}},
    {"Room 3", "You are in a bright room with a window to the north.", {"north", "east"}},
    {"Room 4", "You are in a large room with doors to the north, east, and west.", {"north", "east", "west"}},
    {"Room 5", "You are in a room with a chest and a door to the south.", {"", "south"}}
};

int main() {
    char currentRoom[10];
    strcpy(currentRoom, rooms[0].name); // Start in Room 1

    while (1) {
        printf("\n%s\n%s\n", rooms[strlen(currentRoom) - 1].description, "> ");
        char input[10];
        scanf("%s", input);

        if (strlen(input) == 0) continue;

        if (strcmp(input, "quit") == 0) {
            printf("Goodbye!\n");
            return 0;
        }

        int exitIndex = -1;
        for (int i = 0; i < 4; i++) {
            if (strcmp(input, rooms[strlen(currentRoom) - 1].exits[i]) == 0) {
                exitIndex = i;
                break;
            }
        }

        if (exitIndex != -1) {
            strcpy(currentRoom, rooms[strlen(currentRoom) - 1].exits[exitIndex]);
        } else {
            printf("You can't go that way.\n");
        }
    }

    return 0;
}