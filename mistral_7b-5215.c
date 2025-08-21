//MISTRAL-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 100
#define MAX_ROOM 10

typedef struct {
    char name[MAX_LINE];
    char description[MAX_LINE];
    char exits[MAX_ROOM][MAX_LINE];
    int num_exits;
} Room;

Room rooms[MAX_ROOM];
int current_room = 0;

void look(int room) {
    printf("%s\n", rooms[room].description);
}

void go(int direction) {
    int next_room = current_room;
    int i;

    for (i = 0; i < rooms[current_room].num_exits; i++) {
        if (strcmp(rooms[current_room].exits[i], direction) == 0) {
            next_room = strtol(rooms[current_room].exits[i + 1], NULL, 10);
            break;
        }
    }

    if (next_room == -1) {
        printf("You can't go that way.\n");
    } else {
        current_room = next_room;
        look(current_room);
    }
}

int main() {
    int i, j;
    char line[MAX_LINE];
    char *token;

    // Initialize rooms
    strcpy(rooms[0].name, "Lobby");
    strcpy(rooms[0].description, "You are in the lobby of an old mansion.\nThere are doors to the east and west.\n");
    strcpy(rooms[0].exits[0], "east");
    strcpy(rooms[0].exits[1], "west");
    rooms[0].num_exits = 2;

    strcpy(rooms[1].name, "Library");
    strcpy(rooms[1].description, "You are in the library, filled with dusty books.\nThere is a door to the north.\n");
    rooms[1].num_exits = 1;

    strcpy(rooms[2].name, "Kitchen");
    strcpy(rooms[2].description, "You are in the old, cluttered kitchen.\nThere is a door to the south.\n");
    rooms[2].num_exits = 1;

    current_room = 0;

    while (1) {
        printf("%s> ", rooms[current_room].name);
        fgets(line, MAX_LINE, stdin);
        line[strlen(line) - 1] = '\0';

        token = strtok(line, " ");

        if (strcmp(token, "look") == 0) {
            look(current_room);
        } else if (strcmp(token, "go") == 0) {
            if (token[1] != ' ') {
                go(token + 1);
            } else {
                printf("Which direction?\n");
            }
        }
    }

    return 0;
}