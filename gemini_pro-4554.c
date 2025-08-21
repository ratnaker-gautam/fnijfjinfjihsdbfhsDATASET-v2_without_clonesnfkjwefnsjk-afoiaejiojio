//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_NAME_LENGTH 20

typedef struct room {
    char name[MAX_NAME_LENGTH];
    char description[256];
    struct room *n, *s, *e, *w;
} room;

room rooms[MAX_ROOMS];
int num_rooms = 0;

void add_room(char *name, char *description) {
    if (num_rooms >= MAX_ROOMS) {
        printf("Error: Too many rooms\n");
        return;
    }

    strcpy(rooms[num_rooms].name, name);
    strcpy(rooms[num_rooms].description, description);
    rooms[num_rooms].n = NULL;
    rooms[num_rooms].s = NULL;
    rooms[num_rooms].e = NULL;
    rooms[num_rooms].w = NULL;
    num_rooms++;
}

void connect_rooms(room *r1, room *r2, char direction) {
    switch (direction) {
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
        default:
            printf("Error: Invalid direction\n");
            break;
    }
}

void print_room(room *r) {
    printf("%s\n%s", r->name, r->description);
    if (r->n != NULL) {
        printf("To the north is %s\n", r->n->name);
    }
    if (r->s != NULL) {
        printf("To the south is %s\n", r->s->name);
    }
    if (r->e != NULL) {
        printf("To the east is %s\n", r->e->name);
    }
    if (r->w != NULL) {
        printf("To the west is %s\n", r->w->name);
    }
}

int main() {
    add_room("The Entrance", "You enter a large, dark room. The only light comes from a small window high on the south wall.");
    add_room("The Great Hall", "The Great Hall is a vast, open space with a high ceiling. The walls are lined with suits of armor and banners.");
    add_room("The Library", "The Library is a large, quiet room with shelves full of books. A large fireplace crackles in the corner.");
    add_room("The Dungeon", "The Dungeon is a dark, gloomy place. The walls are damp and the air is cold. You can hear the sound of dripping water.");
    add_room("The Treasure Room", "The Treasure Room is a small, windowless room. The walls are lined with gold and jewels.");

    connect_rooms(&rooms[0], &rooms[1], 'n');
    connect_rooms(&rooms[1], &rooms[0], 's');
    connect_rooms(&rooms[1], &rooms[2], 'e');
    connect_rooms(&rooms[2], &rooms[1], 'w');
    connect_rooms(&rooms[1], &rooms[3], 's');
    connect_rooms(&rooms[3], &rooms[1], 'n');
    connect_rooms(&rooms[3], &rooms[4], 'e');
    connect_rooms(&rooms[4], &rooms[3], 'w');

    room *current_room = &rooms[0];

    while (1) {
        print_room(current_room);

        char input[80];
        printf("> ");
        fgets(input, 80, stdin);

        if (strcmp(input, "n\n") == 0 && current_room->n != NULL) {
            current_room = current_room->n;
        } else if (strcmp(input, "s\n") == 0 && current_room->s != NULL) {
            current_room = current_room->s;
        } else if (strcmp(input, "e\n") == 0 && current_room->e != NULL) {
            current_room = current_room->e;
        } else if (strcmp(input, "w\n") == 0 && current_room->w != NULL) {
            current_room = current_room->w;
        } else if (strcmp(input, "quit\n") == 0) {
            break;
        } else {
            printf("Invalid command\n");
        }
    }

    return 0;
}