//MISTRAL-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 256
#define MAX_ROOM 10

typedef struct {
    char name[50];
    char description[100];
    char exits[5][10];
    int hasItem;
} Room;

Room rooms[MAX_ROOM];

int main() {
    int currentRoom = 0;
    char input[MAX_INPUT];
    char command[20];

    // Initialize rooms
    strcpy(rooms[0].name, "Kitchen");
    strcpy(rooms[0].description, "You are in the kitchen. There is a table, a fridge and a door leading to the living room.\n");
    rooms[0].hasItem = 1;
    strcpy(rooms[0].exits[0], "living room");

    strcpy(rooms[1].name, "Living Room");
    strcpy(rooms[1].description, "You are in the living room. There is a sofa, a TV and a door leading to the kitchen.\n");

    // Set up initial room
    rooms[currentRoom].hasItem = 1;

    while (1) {
        printf("%s\n%s\n", rooms[currentRoom].description, rooms[currentRoom].exits[0] ? "Exits:\n  " : "There are no exits.\n");
        printf("> ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = '\0';
        sscanf(input, "%s %s", command, input);

        if (strcmp(command, "go") == 0) {
            int nextRoom = -1;
            for (int i = 0; i < 5; i++) {
                if (strcmp(rooms[currentRoom].exits[i], input) == 0) {
                    nextRoom = i;
                    break;
                }
            }

            if (nextRoom >= 0) {
                currentRoom = nextRoom;
            } else {
                printf("You cannot go that way.\n");
            }
        } else if (strcmp(command, "take") == 0) {
            if (strcmp(input, "apple") == 0 && rooms[currentRoom].hasItem) {
                printf("You took an apple.\n");
                rooms[currentRoom].hasItem = 0;
            } else {
                printf("There is no apple here.\n");
            }
        } else if (strcmp(command, "quit") == 0) {
            break;
        } else {
            printf("I don't understand that command.\n");
        }
    }

    return 0;
}