//MISTRAL-7B DATASET v1.0 Category: Terminal Based Game ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 256
#define NUM_ROOMS 5

typedef struct {
    char name[MAX_LEN];
    char description[MAX_LEN];
    int connections[NUM_ROOMS];
} Room;

Room rooms[NUM_ROOMS];

int current_room = 0;

void setup() {
    int i;
    for (i = 0; i < NUM_ROOMS; i++) {
        sprintf(rooms[i].name, "Room %d", i + 1);
        strcpy(rooms[i].description, "You are in a empty room.\n");
        rooms[i].connections[0] = -1;
        rooms[i].connections[1] = i + 1;
        if (i == NUM_ROOMS - 1) {
            rooms[i].connections[2] = 0;
        } else {
            rooms[i].connections[2] = i + 2;
        }
    }

    strcpy(rooms[0].description, "You are in a small, dimly lit room.\n"
                                 "There is a door to the north.\n");

    strcpy(rooms[1].description, "You are in a room with a table.\n"
                                 "There is a door to the east.\n");

    strcpy(rooms[2].description, "You are in a room with a fireplace.\n"
                                 "There is a door to the south.\n");

    strcpy(rooms[3].description, "You are in a room with a bed.\n"
                                 "There is a door to the west.\n");

    strcpy(rooms[4].description, "You are in a large, open room.\n"
                                 "There is a door to the north.\n");
}

void describe_room() {
    printf("%s", rooms[current_room].description);
}

void move_room(int direction) {
    int next_room = current_room;
    next_room = rooms[current_room].connections[direction];
    if (next_room == -1) {
        printf("You cannot go that way.\n");
    } else {
        current_room = next_room;
        describe_room();
    }
}

int main() {
    setup();
    describe_room();

    char command[MAX_LEN];
    while (1) {
        printf("> ");
        fgets(command, MAX_LEN, stdin);
        command[strcspn(command, "\n")] = '\0';

        if (strcmp(command, "quit") == 0) {
            break;
        } else if (strcmp(command, "go north") == 0) {
            move_room(0);
        } else if (strcmp(command, "go east") == 0) {
            move_room(1);
        } else if (strcmp(command, "go south") == 0) {
            move_room(2);
        } else if (strcmp(command, "go west") == 0) {
            move_room(3);
        } else {
            printf("I don't understand that command.\n");
        }
    }

    return 0;
}