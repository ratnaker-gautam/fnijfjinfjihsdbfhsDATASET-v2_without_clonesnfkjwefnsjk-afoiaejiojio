//MISTRAL-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOM 10
#define MAX_DESCRIPTION 50
#define MAX_OBJECT 10

typedef struct {
    char name[MAX_ROOM][MAX_DESCRIPTION];
    char description[MAX_DESCRIPTION][MAX_DESCRIPTION];
    int north, east, south, west;
    int object[MAX_OBJECT];
} Room;

Room rooms[MAX_ROOM];
int current_room = 0;

void setup() {
    rooms[0].north = 1;
    strcpy(rooms[0].name, "Kitchen");
    strcpy(rooms[0].description, "You are in the kitchen. There is a table and a door to the north.");

    rooms[1].south = 0;
    strcpy(rooms[1].name, "Living Room");
    strcpy(rooms[1].description, "You are in the living room. There is a sofa and a door to the south leading to the kitchen.");

    current_room = 0;
}

void look() {
    printf("%s\n", rooms[current_room].description);
}

void go(int direction) {
    if (rooms[current_room].north == direction) {
        current_room = rooms[current_room].north;
    } else if (rooms[current_room].east == direction) {
        current_room = rooms[current_room].east;
    } else if (rooms[current_room].south == direction) {
        current_room = rooms[current_room].south;
    } else if (rooms[current_room].west == direction) {
        current_room = rooms[current_room].west;
    } else {
        printf("There is no door in that direction.\n");
    }
}

void take(int object) {
    if (rooms[current_room].object[object] > 0) {
        rooms[current_room].object[object]--;
        printf("You picked up %s.\n", "an apple"); // replace "an apple" with the name of the object
    } else {
        printf("There is no %s here.\n", "apple"); // replace "apple" with the name of the object
    }
}

int main() {
    setup();

    char command[MAX_DESCRIPTION];
    while (1) {
        printf("> ");
        scanf("%s", command);

        if (strcmp(command, "look") == 0) {
            look();
        } else if (strcmp(command, "go") == 0) {
            char direction[MAX_DESCRIPTION];
            scanf("%s", direction);
            if (strcmp(direction, "north") == 0) {
                go(1);
            } else if (strcmp(direction, "east") == 0) {
                go(2);
            } else if (strcmp(direction, "south") == 0) {
                go(-1);
            } else if (strcmp(direction, "west") == 0) {
                go(-2);
            } else {
                printf("Invalid direction.\n");
            }
        } else if (strcmp(command, "take") == 0) {
            int object;
            scanf("%d", &object);
            take(object);
        }
    }

    return 0;
}