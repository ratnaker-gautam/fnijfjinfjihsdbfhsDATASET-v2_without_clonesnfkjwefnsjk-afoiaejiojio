//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 10
#define ROOM_MIN 5
#define ROOM_MAX 15

int map[HEIGHT][WIDTH];
int rooms[10][3];
int roomsCount = 0;

void generateRoom(int x, int y, int width, int height) {
    for (int i = y; i < y + height; i++) {
        for (int j = x; j < x + width; j++) {
            map[i][j] = 1;
        }
    }

    rooms[roomsCount][0] = x;
    rooms[roomsCount][1] = y;
    rooms[roomsCount][2] = width;
    roomsCount++;
}

void generateDungeon() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j] = 0;
        }
    }

    int corridorLength = rand() % (HEIGHT / 2) + 1;
    int corridorX1 = rand() % (WIDTH - (ROOM_MAX + 2));
    int corridorX2 = corridorX1 + ROOM_MAX + 1;

    map[rand() % HEIGHT][0] = 1;
    map[rand() % HEIGHT][WIDTH - 1] = 1;

    generateRoom(corridorX1, rand() % (HEIGHT - corridorLength), ROOM_MAX, corridorLength);
    generateRoom(corridorX2, rand() % (HEIGHT - corridorLength), ROOM_MAX, corridorLength);

    for (int i = 0; i < roomsCount; i++) {
        int roomX = rooms[i][0];
        int roomY = rooms[i][1];
        int roomWidth = rooms[i][2];

        for (int x = roomX - 1; x <= roomX + roomWidth + 1; x++) {
            for (int y = roomY - 1; y <= roomY + roomWidth + 1; y++) {
                if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
                    map[y][x] = 2;
                } else {
                    map[y][x] = 0;
                }
            }
        }
    }
}

void printMap() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    generateDungeon();
    printMap();

    return 0;
}