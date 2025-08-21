//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 50
#define MAP_HEIGHT 50
#define MAP_ROOMS 10
#define MAP_ROOM_SIZE 5
#define MAP_ROOM_MIN_SIZE 3
#define MAP_ROOM_MAX_SIZE 7
#define MAP_ROOM_MIN_DISTANCE 2
#define MAP_ROOM_MAX_DISTANCE 4
#define MAP_ROOM_MIN_WIDTH 2
#define MAP_ROOM_MAX_WIDTH 4
#define MAP_ROOM_MIN_HEIGHT 2
#define MAP_ROOM_MAX_HEIGHT 4
#define MAP_ROOM_MAX_TRIES 100

typedef struct {
    int x, y;
    int width, height;
} Room;

Room map[MAP_HEIGHT][MAP_WIDTH];

void generate_map() {
    srand(time(NULL));
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j].x = i;
            map[i][j].y = j;
            map[i][j].width = rand() % (MAP_ROOM_MAX_SIZE - MAP_ROOM_MIN_SIZE + 1) + MAP_ROOM_MIN_SIZE;
            map[i][j].height = rand() % (MAP_ROOM_MAX_SIZE - MAP_ROOM_MIN_SIZE + 1) + MAP_ROOM_MIN_SIZE;
        }
    }
    int tries = 0;
    while (tries < MAP_ROOM_MAX_TRIES) {
        int x = rand() % MAP_WIDTH;
        int y = rand() % MAP_HEIGHT;
        if (map[y][x].width >= MAP_ROOM_MIN_SIZE && map[y][x].height >= MAP_ROOM_MIN_SIZE) {
            int dx = rand() % (MAP_ROOM_MAX_DISTANCE - MAP_ROOM_MIN_DISTANCE + 1) + MAP_ROOM_MIN_DISTANCE;
            int dy = rand() % (MAP_ROOM_MAX_DISTANCE - MAP_ROOM_MIN_DISTANCE + 1) + MAP_ROOM_MIN_DISTANCE;
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < MAP_WIDTH && ny >= 0 && ny < MAP_HEIGHT) {
                int nw = map[y][x].width + map[ny][nx].width;
                int nh = map[y][x].height + map[ny][nx].height;
                if (nw >= MAP_ROOM_MIN_SIZE && nh >= MAP_ROOM_MIN_SIZE) {
                    map[y][x].width = nw;
                    map[y][x].height = nh;
                    map[ny][nx].width = nw;
                    map[ny][nx].height = nh;
                    tries = 0;
                }
            }
        }
        tries++;
    }
}

void print_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("#");
            for (int k = 0; k < map[i][j].width; k++) {
                printf(" ");
            }
            printf("#\n");
        }
    }
}

int main() {
    generate_map();
    print_map();
    return 0;
}