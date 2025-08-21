//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ROOM 100
#define MAX_COMMAND 100
#define MAX_NAME 20
#define MAX_DESCRIPTION 200

struct Room {
    char name[MAX_NAME];
    char description[MAX_DESCRIPTION];
    char* command[MAX_COMMAND];
    int next_room;
};

int main() {
    struct Room rooms[MAX_ROOM];
    int current_room = 0;

    printf("Welcome to the Text-Based Adventure Game!\n\n");

    printf("You find yourself in a dark room. There is a door to your left and a door to your right.\n\n");
    strcpy(rooms[current_room].name, "Dark Room");
    strcpy(rooms[current_room].description, "There is a door to your left and a door to your right.");
    strcpy(rooms[current_room].command[0], "left");
    strcpy(rooms[current_room].command[1], "right");
    rooms[current_room].next_room = 1;

    printf("> ");
    fgets(rooms[current_room].command[2], MAX_COMMAND, stdin);

    if (strcmp(rooms[current_room].command[2], "left") == 0) {
        current_room = rooms[current_room].next_room;
        printf("You enter the next room.\n");
    } else if (strcmp(rooms[current_room].command[2], "right") == 0) {
        current_room = rooms[current_room].next_room;
        printf("You enter the next room.\n");
    } else {
        printf("I don't understand that command.\n");
    }

    while (current_room!= -1) {
        printf("You are in the %s.\n", rooms[current_room].name);
        printf("> ");
        fgets(rooms[current_room].command[2], MAX_COMMAND, stdin);

        if (strcmp(rooms[current_room].command[2], "quit") == 0) {
            current_room = -1;
        } else {
            strcpy(rooms[current_room].command[2], "");
            current_room = rooms[current_room].next_room;
            printf("You enter the next room.\n");
        }
    }

    return 0;
}