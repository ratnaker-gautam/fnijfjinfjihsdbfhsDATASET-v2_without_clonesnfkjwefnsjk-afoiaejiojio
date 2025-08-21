//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CMD_LEN 80
#define MAX_ROOM_DESC_LEN 256
#define MAX_ROOM_DESC_COUNT 10

typedef struct room {
    char *desc;
    struct room *n, *s, *e, *w;
} room;

room rooms[MAX_ROOM_DESC_COUNT];

void init_rooms() {
    for (int i = 0; i < MAX_ROOM_DESC_COUNT; i++) {
        rooms[i].desc = NULL;
        rooms[i].n = NULL;
        rooms[i].s = NULL;
        rooms[i].e = NULL;
        rooms[i].w = NULL;
    }
}

void add_room(char *desc) {
    for (int i = 0; i < MAX_ROOM_DESC_COUNT; i++) {
        if (rooms[i].desc == NULL) {
            rooms[i].desc = strdup(desc);
            break;
        }
    }
}

void connect_rooms(room *r1, room *r2, char dir) {
    switch (dir) {
        case 'n':
            r1->n = r2;
            break;
        case 's':
            r1->s = r2;
            break;
        case 'e':
            r1->e = r2;
            break;
        case 'w':
            r1->w = r2;
            break;
    }
}

void print_room(room *r) {
    printf("%s\n", r->desc);
}

void play_game() {
    room *current_room = &rooms[0];

    while (1) {
        print_room(current_room);

        char cmd[MAX_CMD_LEN];
        printf("> ");
        fgets(cmd, MAX_CMD_LEN, stdin);

        if (strcmp(cmd, "n\n") == 0) {
            if (current_room->n != NULL) {
                current_room = current_room->n;
            } else {
                printf("You can't go that way.\n");
            }
        } else if (strcmp(cmd, "s\n") == 0) {
            if (current_room->s != NULL) {
                current_room = current_room->s;
            } else {
                printf("You can't go that way.\n");
            }
        } else if (strcmp(cmd, "e\n") == 0) {
            if (current_room->e != NULL) {
                current_room = current_room->e;
            } else {
                printf("You can't go that way.\n");
            }
        } else if (strcmp(cmd, "w\n") == 0) {
            if (current_room->w != NULL) {
                current_room = current_room->w;
            } else {
                printf("You can't go that way.\n");
            }
        } else if (strcmp(cmd, "quit\n") == 0) {
            break;
        } else {
            printf("I don't understand that command.\n");
        }
    }
}

int main() {
    init_rooms();

    add_room("You are in a dark room.");
    add_room("You are in a hallway.");
    add_room("You are in a kitchen.");
    add_room("You are in a bedroom.");

    connect_rooms(&rooms[0], &rooms[1], 'n');
    connect_rooms(&rooms[1], &rooms[2], 'e');
    connect_rooms(&rooms[2], &rooms[3], 's');
    connect_rooms(&rooms[3], &rooms[0], 'w');

    play_game();

    return 0;
}