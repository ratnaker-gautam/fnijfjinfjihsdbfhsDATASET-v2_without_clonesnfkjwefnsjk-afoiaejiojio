//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_EXITS 5

typedef struct {
    char name[20];
    char description[80];
    int exits[MAX_EXITS];
    int num_exits;
} room;

room rooms[MAX_ROOMS];
int num_rooms;

int current_room;

void init_game() {
    num_rooms = 0;
    current_room = 0;
}

void add_room(char *name, char *description) {
    strcpy(rooms[num_rooms].name, name);
    strcpy(rooms[num_rooms].description, description);
    rooms[num_rooms].num_exits = 0;
    num_rooms++;
}

void add_exit(int room, int exit) {
    rooms[room].exits[rooms[room].num_exits++] = exit;
}

void print_room() {
    printf("%s\n", rooms[current_room].name);
    printf("%s\n", rooms[current_room].description);
    for (int i = 0; i < rooms[current_room].num_exits; i++) {
        printf("Exit %d: %s\n", i + 1, rooms[rooms[current_room].exits[i]].name);
    }
}

void process_input() {
    char input[20];
    scanf("%s", input);
    if (strcmp(input, "n") == 0) {
        current_room = rooms[current_room].exits[0];
    } else if (strcmp(input, "s") == 0) {
        current_room = rooms[current_room].exits[1];
    } else if (strcmp(input, "e") == 0) {
        current_room = rooms[current_room].exits[2];
    } else if (strcmp(input, "w") == 0) {
        current_room = rooms[current_room].exits[3];
    } else if (strcmp(input, "q") == 0) {
        exit(0);
    }
}

int main() {
    init_game();

    add_room("The Foyer", "You are standing in the foyer of a large house. The house is dark and quiet. You can hear the sound of wind blowing outside.");
    add_room("The Living Room", "You are now in the living room. The room is furnished with a couch, a coffee table, and a fireplace.");
    add_room("The Dining Room", "You are now in the dining room. The room is furnished with a large table and chairs.");
    add_room("The Kitchen", "You are now in the kitchen. The room is furnished with a stove, a refrigerator, and a sink.");
    add_room("The Master Bedroom", "You are now in the master bedroom. The room is furnished with a bed, a dresser, and a nightstand.");

    add_exit(0, 1);
    add_exit(0, 2);
    add_exit(0, 3);
    add_exit(1, 0);
    add_exit(1, 2);
    add_exit(2, 0);
    add_exit(2, 1);
    add_exit(2, 3);
    add_exit(3, 0);
    add_exit(3, 2);

    while (1) {
        print_room();
        process_input();
    }

    return 0;
}