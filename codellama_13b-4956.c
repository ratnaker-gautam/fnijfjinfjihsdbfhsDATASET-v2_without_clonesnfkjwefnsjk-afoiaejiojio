//Code Llama-13B DATASET v1.0 Category: Text-Based Adventure Game ; Style: Ken Thompson
/*
 * A Text-Based Adventure Game
 *
 * by Ken Thompson
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT 100
#define MAX_ROOMS 10

typedef struct {
    char name[MAX_INPUT];
    char description[MAX_INPUT];
    int exits[4];
} room_t;

room_t rooms[MAX_ROOMS];

int current_room = 0;

void print_room(room_t *room) {
    printf("You are in room %d.\n", current_room);
    printf("Name: %s\n", room->name);
    printf("Description: %s\n", room->description);
}

void print_exits(room_t *room) {
    printf("Exits: ");
    if (room->exits[0] != -1) {
        printf("North ");
    }
    if (room->exits[1] != -1) {
        printf("South ");
    }
    if (room->exits[2] != -1) {
        printf("East ");
    }
    if (room->exits[3] != -1) {
        printf("West ");
    }
    printf("\n");
}

void move_room(int direction) {
    current_room = rooms[current_room].exits[direction];
}

int main() {
    // Initialize rooms
    strcpy(rooms[0].name, "Starting Room");
    strcpy(rooms[0].description, "You are in a small, dimly lit room with a low ceiling.");
    rooms[0].exits[0] = 1;
    rooms[0].exits[1] = -1;
    rooms[0].exits[2] = -1;
    rooms[0].exits[3] = -1;

    strcpy(rooms[1].name, "Empty Room");
    strcpy(rooms[1].description, "You are in an empty room with nothing but walls.");
    rooms[1].exits[0] = -1;
    rooms[1].exits[1] = -1;
    rooms[1].exits[2] = -1;
    rooms[1].exits[3] = -1;

    strcpy(rooms[2].name, "Secret Room");
    strcpy(rooms[2].description, "You are in a secret room that you didn't know existed.");
    rooms[2].exits[0] = -1;
    rooms[2].exits[1] = -1;
    rooms[2].exits[2] = -1;
    rooms[2].exits[3] = -1;

    // Start game
    print_room(&rooms[current_room]);
    print_exits(&rooms[current_room]);

    while (1) {
        printf("Enter a command: ");
        char input[MAX_INPUT];
        fgets(input, MAX_INPUT, stdin);

        if (strcmp(input, "north\n") == 0) {
            move_room(0);
        } else if (strcmp(input, "south\n") == 0) {
            move_room(1);
        } else if (strcmp(input, "east\n") == 0) {
            move_room(2);
        } else if (strcmp(input, "west\n") == 0) {
            move_room(3);
        } else {
            printf("Invalid command.\n");
        }

        print_room(&rooms[current_room]);
        print_exits(&rooms[current_room]);
    }

    return 0;
}