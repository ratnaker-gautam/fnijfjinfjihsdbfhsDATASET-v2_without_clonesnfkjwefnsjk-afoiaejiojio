//MISTRAL-7B DATASET v1.0 Category: Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOM 10

typedef struct {
    char name[20];
    char description[100];
    int east, west, north, south;
} Room;

Room rooms[MAX_ROOM];
int current_room = 0;

void create_room(int number, const char *name, const char *description) {
    strcpy(rooms[number].name, name);
    strcpy(rooms[number].description, description);
    rooms[number].east = -1;
    rooms[number].west = -1;
    rooms[number].north = -1;
    rooms[number].south = -1;
}

void init_rooms() {
    create_room(0, "Entrance Hall",
                 "You are in the entrance hall of a large castle. "
                 "Doors lead to the north and east.");
    create_room(1, "Library",
                 "A large, quiet room filled with books. "
                 "Doors lead to the west and south.");
    create_room(2, "Ballroom",
                 "A large, open room with a dance floor. "
                 "Doors lead to the east.");

    rooms[0].east = 1;
    rooms[0].north = 3;

    rooms[1].west = 0;
    rooms[1].south = 2;

    rooms[2].east = 0;

    rooms[3].north = 0;
}

void describe_room() {
    printf("%s\n%s\n", rooms[current_room].name, rooms[current_room].description);
}

void go_room(int direction) {
    if (rooms[current_room].east == direction) {
        current_room = rooms[current_room].east;
    } else if (rooms[current_room].west == direction) {
        current_room = rooms[current_room].west;
    } else if (rooms[current_room].north == direction) {
        current_room = rooms[current_room].north;
    } else if (rooms[current_room].south == direction) {
        current_room = rooms[current_room].south;
    } else {
        printf("There is no door in that direction.\n");
    }
}

int main() {
    init_rooms();
    describe_room();

    while (1) {
        char command[10];
        char direction[3];

        printf("\nWhere would you like to go? (north, south, east, west): ");
        scanf("%s", command);

        if (strncmp(command, "quit", 4) == 0) {
            break;
        } else if (strncmp(command, "north", 4) == 0) {
            strcpy(direction, "north");
        } else if (strncmp(command, "south", 4) == 0) {
            strcpy(direction, "south");
        } else if (strncmp(command, "east", 3) == 0) {
            strcpy(direction, "east");
        } else if (strncmp(command, "west", 3) == 0) {
            strcpy(direction, "west");
        } else {
            printf("Invalid command.\n");
            continue;
        }

        go_room(direction[0] == 'n' ? 1 :
                 direction[0] == 's' ? -1 :
                 direction[0] == 'e' ? 1 : -1);

        describe_room();
    }

    return 0;
}