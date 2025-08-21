//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_NAME 20

typedef struct room {
    char name[MAX_NAME];
    char description[256];
    struct room *north;
    struct room *south;
    struct room *east;
    struct room *west;
} room;

room rooms[MAX_ROOMS];
int num_rooms = 0;

void add_room(char *name, char *description) {
    if (num_rooms < MAX_ROOMS) {
        strcpy(rooms[num_rooms].name, name);
        strcpy(rooms[num_rooms].description, description);
        rooms[num_rooms].north = NULL;
        rooms[num_rooms].south = NULL;
        rooms[num_rooms].east = NULL;
        rooms[num_rooms].west = NULL;
        num_rooms++;
    }
}

void connect_rooms(room *room1, room *room2, char *direction) {
    if (strcmp(direction, "north") == 0) {
        room1->north = room2;
    } else if (strcmp(direction, "south") == 0) {
        room1->south = room2;
    } else if (strcmp(direction, "east") == 0) {
        room1->east = room2;
    } else if (strcmp(direction, "west") == 0) {
        room1->west = room2;
    }
}

void print_room(room *room) {
    printf("%s\n", room->name);
    printf("%s\n", room->description);
}

int main() {
    add_room("The Foyer", "You are in the foyer of a large house. There is a door to the north and a door to the east.");
    add_room("The Living Room", "You are in the living room. There is a door to the south and a door to the west.");
    add_room("The Kitchen", "You are in the kitchen. There is a door to the east.");
    add_room("The Dining Room", "You are in the dining room. There is a door to the west.");
    add_room("The Master Bedroom", "You are in the master bedroom. There is a door to the south.");
    add_room("The Guest Bedroom", "You are in the guest bedroom. There is a door to the north.");
    add_room("The Bathroom", "You are in the bathroom. There is a door to the west.");
    add_room("The Attic", "You are in the attic. There is a door to the south.");
    add_room("The Basement", "You are in the basement. There is a door to the north.");
    add_room("The Secret Room", "You are in the secret room. There is a door to the east.");

    connect_rooms(&rooms[0], &rooms[1], "north");
    connect_rooms(&rooms[0], &rooms[2], "east");
    connect_rooms(&rooms[1], &rooms[0], "south");
    connect_rooms(&rooms[1], &rooms[3], "west");
    connect_rooms(&rooms[2], &rooms[0], "west");
    connect_rooms(&rooms[2], &rooms[4], "east");
    connect_rooms(&rooms[3], &rooms[1], "east");
    connect_rooms(&rooms[4], &rooms[2], "west");
    connect_rooms(&rooms[4], &rooms[5], "south");
    connect_rooms(&rooms[5], &rooms[4], "north");
    connect_rooms(&rooms[5], &rooms[6], "west");
    connect_rooms(&rooms[6], &rooms[5], "east");
    connect_rooms(&rooms[6], &rooms[7], "south");
    connect_rooms(&rooms[7], &rooms[6], "north");
    connect_rooms(&rooms[7], &rooms[8], "south");
    connect_rooms(&rooms[8], &rooms[7], "north");
    connect_rooms(&rooms[8], &rooms[9], "east");
    connect_rooms(&rooms[9], &rooms[8], "west");

    room *current_room = &rooms[0];

    while (1) {
        print_room(current_room);

        char input[256];
        printf("> ");
        fgets(input, sizeof(input), stdin);

        if (strcmp(input, "north\n") == 0) {
            if (current_room->north != NULL) {
                current_room = current_room->north;
            } else {
                printf("There is no door to the north.\n");
            }
        } else if (strcmp(input, "south\n") == 0) {
            if (current_room->south != NULL) {
                current_room = current_room->south;
            } else {
                printf("There is no door to the south.\n");
            }
        } else if (strcmp(input, "east\n") == 0) {
            if (current_room->east != NULL) {
                current_room = current_room->east;
            } else {
                printf("There is no door to the east.\n");
            }
        } else if (strcmp(input, "west\n") == 0) {
            if (current_room->west != NULL) {
                current_room = current_room->west;
            } else {
                printf("There is no door to the west.\n");
            }
        } else if (strcmp(input, "quit\n") == 0) {
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}