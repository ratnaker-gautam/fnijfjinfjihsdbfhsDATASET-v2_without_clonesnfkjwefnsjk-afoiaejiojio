//MISTRAL-7B DATASET v1.0 Category: Terminal Based Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOM 10
#define MAX_DESC 256

typedef struct {
    char name[MAX_DESC];
    char desc[MAX_DESC];
    int north, south, east, west;
} room_t;

room_t rooms[MAX_ROOM];
int current_room = 0;

void create_room(int number, char *name, char *desc) {
    strcpy(rooms[number].name, name);
    strcpy(rooms[number].desc, desc);
    rooms[number].north = -1;
    rooms[number].south = -1;
    rooms[number].east = -1;
    rooms[number].west = -1;
}

void setup_game() {
    int i;

    create_room(0, "You are in a dark room.", "The only thing you can hear is the sound of your own breathing.");
    create_room(1, "A long corridor.", "The corridor goes north and south. To the north, you see a dimly lit room. To the south, it's darker.");
    create_room(2, "A dimly lit room.", "There's a table with a candle in the middle. To the east, there's a door.");

    rooms[0].north = 1;
    rooms[1].south = 0;
    rooms[1].north = 2;
    rooms[2].east = 3;

    current_room = 0;
}

void look_around() {
    printf("%s\n", rooms[current_room].desc);
}

void go_room(int room) {
    if (room == current_room) {
        printf("You're already in that room.\n");
        return;
    }

    if (rooms[room].north == current_room) {
        printf("You go north.\n");
        current_room = room;
    } else if (rooms[room].south == current_room) {
        printf("You go south.\n");
        current_room = room;
    } else if (rooms[room].east == current_room) {
        printf("You go east.\n");
        current_room = room;
    } else if (rooms[room].west == current_room) {
        printf("You go west.\n");
        current_room = room;
    } else {
        printf("There's no way out in that direction.\n");
    }
}

int main() {
    setup_game();

    char command[MAX_DESC];
    int num;

    while (1) {
        printf("%s> ", rooms[current_room].name);
        scanf("%s", command);

        if (strstr(command, "look") != NULL) {
            look_around();
        } else if (sscanf(command, "%d", &num) == 1) {
            go_room(num);
        }
    }

    return 0;
}