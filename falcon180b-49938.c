//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 20
#define MAX_ENEMIES 100
#define MAX_PLAYERS 2

enum RoomType {
    ROOM_EMPTY,
    ROOM_ENEMY,
    ROOM_PLAYER
};

enum Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

struct Room {
    enum RoomType type;
    int x;
    int y;
};

struct Player {
    int x;
    int y;
    int health;
};

void generateMap(struct Room map[MAX_ROOMS]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < MAX_ROOMS; i++) {
        map[i].type = ROOM_EMPTY;
        map[i].x = i % 10;
        map[i].y = i / 10;
    }
    for (i = 0; i < MAX_ENEMIES; i++) {
        int x, y;
        do {
            x = rand() % 10;
            y = rand() % 10;
        } while (map[y * 10 + x].type!= ROOM_EMPTY);
        map[y * 10 + x].type = ROOM_ENEMY;
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        int x, y;
        do {
            x = rand() % 10;
            y = rand() % 10;
        } while (map[y * 10 + x].type!= ROOM_EMPTY);
        map[y * 10 + x].type = ROOM_PLAYER;
    }
}

void printMap(struct Room map[MAX_ROOMS]) {
    int i, j;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            switch (map[i * 10 + j].type) {
                case ROOM_EMPTY:
                    printf(".");
                    break;
                case ROOM_ENEMY:
                    printf("E");
                    break;
                case ROOM_PLAYER:
                    printf("P");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    struct Room map[MAX_ROOMS];
    generateMap(map);
    printMap(map);
    return 0;
}