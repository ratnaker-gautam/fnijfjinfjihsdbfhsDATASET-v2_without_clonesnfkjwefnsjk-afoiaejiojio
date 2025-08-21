//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_ROOMS 100
#define MAX_ROOM_SIZE 10

struct room {
    int x, y;
    int w, h;
};

void generate_room(struct room *room) {
    room->x = rand() % WIDTH;
    room->y = rand() % HEIGHT;
    room->w = rand() % MAX_ROOM_SIZE + 1;
    room->h = rand() % MAX_ROOM_SIZE + 1;
}

void generate_map(struct room *rooms, int num_rooms) {
    for (int i = 0; i < num_rooms; i++) {
        generate_room(&rooms[i]);
    }
}

void print_map(struct room *rooms, int num_rooms) {
    for (int i = 0; i < num_rooms; i++) {
        for (int j = rooms[i].x; j < rooms[i].x + rooms[i].w; j++) {
            for (int k = rooms[i].y; k < rooms[i].y + rooms[i].h; k++) {
                printf("#");
            }
        }
    }
}

int main() {
    srand(time(NULL));

    struct room rooms[MAX_ROOMS];
    int num_rooms = 0;

    while (num_rooms < MAX_ROOMS) {
        struct room new_room;
        generate_room(&new_room);

        int overlap = 0;
        for (int i = 0; i < num_rooms; i++) {
            if (new_room.x >= rooms[i].x && new_room.x <= rooms[i].x + rooms[i].w &&
                new_room.y >= rooms[i].y && new_room.y <= rooms[i].y + rooms[i].h) {
                overlap = 1;
                break;
            }
        }

        if (!overlap) {
            rooms[num_rooms] = new_room;
            num_rooms++;
        }
    }

    print_map(rooms, num_rooms);

    return 0;
}