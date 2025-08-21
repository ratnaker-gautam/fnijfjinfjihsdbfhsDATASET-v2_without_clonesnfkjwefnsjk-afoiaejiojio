//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: standalone
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>

#define DUNGEON_WIDTH 80
#define DUNGEON_HEIGHT 21
#define MAX_ROOMS 10

typedef struct {
    int x;
    int y;
    int width;
    int height;
} Room;

typedef struct {
    int x;
    int y;
} Point;

char dungeon[DUNGEON_WIDTH][DUNGEON_HEIGHT];

void generateDungeon() {
    int i, j;

    // Reset dungeon
    for (i = 0; i < DUNGEON_WIDTH; i++) {
        for (j = 0; j < DUNGEON_HEIGHT; j++) {
            dungeon[i][j] = ' ';
        }
    }

    // Create rooms
    int numRooms = rand() % MAX_ROOMS + 1;
    Room rooms[numRooms];
    for (i = 0; i < numRooms; i++) {
        rooms[i].x = rand() % (DUNGEON_WIDTH - 10) + 5;
        rooms[i].y = rand() % (DUNGEON_HEIGHT - 10) + 5;
        rooms[i].width = rand() % 10 + 5;
        rooms[i].height = rand() % 10 + 5;

        // Check for overlap
        for (j = 0; j < i; j++) {
            if (rooms[i].x + rooms[i].width > rooms[j].x &&
                rooms[i].x < rooms[j].x + rooms[j].width &&
                rooms[i].y + rooms[i].height > rooms[j].y &&
                rooms[i].y < rooms[j].y + rooms[j].height) {
                i--;
                break;
            }
        }
    }

    // Draw rooms
    for (i = 0; i < numRooms; i++) {
        for (j = rooms[i].x; j < rooms[i].x + rooms[i].width; j++) {
            for (int k = rooms[i].y; k < rooms[i].y + rooms[i].height; k++) {
                dungeon[j][k] = '.';
            }
        }
    }

    // Connect rooms
    for (i = 0; i < numRooms - 1; i++) {
        Point start = {rooms[i].x + rooms[i].width / 2, rooms[i].y + rooms[i].height / 2};
        Point end = {rooms[i + 1].x + rooms[i + 1].width / 2, rooms[i + 1].y + rooms[i + 1].height / 2};

        // Bresenham's line algorithm
        int dx = abs(end.x - start.x), sx = start.x < end.x ? 1 : -1;
        int dy = abs(end.y - start.y), sy = start.y < end.y ? 1 : -1;
        int err = (dx > dy ? dx : -dy) / 2;

        while (start.x != end.x || start.y != end.y) {
            dungeon[start.x][start.y] = '.';
            int e2 = err;
            if (e2 > -dx) {
                err -= dy;
                start.x += sx;
            }
            if (e2 < dy) {
                err += dx;
                start.y += sy;
            }
        }
    }

    // Place player
    dungeon[DUNGEON_WIDTH / 2][DUNGEON_HEIGHT / 2] = '@';
}

void printDungeon() {
    for (int i = 0; i < DUNGEON_WIDTH; i++) {
        for (int j = 0; j < DUNGEON_HEIGHT; j++) {
            printf("%c", dungeon[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    generateDungeon();
    printDungeon();

    return 0;
}