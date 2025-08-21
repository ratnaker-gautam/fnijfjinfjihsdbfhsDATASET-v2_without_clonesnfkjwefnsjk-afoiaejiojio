//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 25
#define MAX_ROOMS 10

typedef struct {
    int x, y, w, h;
} room;

room rooms[MAX_ROOMS];
int num_rooms = 0;

char map[MAP_WIDTH][MAP_HEIGHT];

void generateMap() {
    memset(map, '.', sizeof(map));

    for (int i = 0; i < num_rooms; i++) {
        for (int x = rooms[i].x; x < rooms[i].x + rooms[i].w; x++) {
            for (int y = rooms[i].y; y < rooms[i].y + rooms[i].h; y++) {
                map[x][y] = '#';
            }
        }
    }
}

void printMap() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            printf("%c", map[x][y]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].x = rand() % MAP_WIDTH;
        rooms[i].y = rand() % MAP_HEIGHT;
        rooms[i].w = rand() % 10 + 1;
        rooms[i].h = rand() % 10 + 1;

        if (i > 0) {
            for (int j = 0; j < i; j++) {
                if (intersects(rooms[i], rooms[j])) {
                    rooms[i].x = rand() % MAP_WIDTH;
                    rooms[i].y = rand() % MAP_HEIGHT;
                    j = -1;
                }
            }
        }

        num_rooms++;
    }

    generateMap();
    printMap();

    return 0;
}

int intersects(room r1, room r2) {
    return r1.x < r2.x + r2.w && r1.x + r1.w > r2.x &&
           r1.y < r2.y + r2.h && r1.y + r1.h > r2.y;
}