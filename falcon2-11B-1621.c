//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOM 100
#define MAX_NAME 20

typedef struct {
    char name[MAX_NAME];
    char description[MAX_NAME];
} Room;

int main() {
    int currentRoom = 0;
    Room rooms[MAX_ROOM];

    // Define some rooms
    strcpy(rooms[0].name, "Start");
    strcpy(rooms[0].description, "You are in a dark room. There are four doors: north, south, east, and west.");

    strcpy(rooms[1].name, "North Room");
    strcpy(rooms[1].description, "You enter a bright room. There are two doors: east and west.");

    strcpy(rooms[2].name, "South Room");
    strcpy(rooms[2].description, "You enter a dimly lit room. There is one door: west.");

    strcpy(rooms[3].name, "East Room");
    strcpy(rooms[3].description, "You enter a dark room. There is one door: south.");

    strcpy(rooms[4].name, "West Room");
    strcpy(rooms[4].description, "You enter a dark room. There is one door: north.");

    // Print the start room
    printf("You are in the %s.\n", rooms[currentRoom].name);
    printf("%s\n", rooms[currentRoom].description);

    // Main game loop
    while (1) {
        // Print the current room
        printf("Current Room: %s\n", rooms[currentRoom].name);
        printf("%s\n", rooms[currentRoom].description);

        // Get user input
        char input[10];
        printf("> ");
        scanf("%s", input);

        // Handle user input
        if (strcmp(input, "north") == 0) {
            if (currentRoom == 0) {
                printf("You can't go that way.\n");
            } else if (currentRoom == 1) {
                currentRoom = 0;
            } else if (currentRoom == 2) {
                currentRoom = 3;
            } else if (currentRoom == 3) {
                currentRoom = 1;
            } else {
                printf("You can't go that way.\n");
            }
        } else if (strcmp(input, "south") == 0) {
            if (currentRoom == 0) {
                printf("You can't go that way.\n");
            } else if (currentRoom == 1) {
                currentRoom = 4;
            } else if (currentRoom == 2) {
                currentRoom = 1;
            } else if (currentRoom == 3) {
                currentRoom = 4;
            } else {
                printf("You can't go that way.\n");
            }
        } else if (strcmp(input, "east") == 0) {
            if (currentRoom == 0) {
                printf("You can't go that way.\n");
            } else if (currentRoom == 1) {
                currentRoom = 4;
            } else if (currentRoom == 2) {
                currentRoom = 2;
            } else if (currentRoom == 3) {
                currentRoom = 4;
            } else {
                printf("You can't go that way.\n");
            }
        } else if (strcmp(input, "west") == 0) {
            if (currentRoom == 0) {
                printf("You can't go that way.\n");
            } else if (currentRoom == 1) {
                currentRoom = 0;
            } else if (currentRoom == 2) {
                currentRoom = 3;
            } else if (currentRoom == 3) {
                currentRoom = 2;
            } else {
                printf("You can't go that way.\n");
            }
        } else {
            printf("I don't understand that command.\n");
        }
    }

    return 0;
}