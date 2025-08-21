//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_ROOMS 20

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point topLeft;
    Point bottomRight;
} Rect;

void generateDungeon(char map[HEIGHT][WIDTH], Point player) {
    int rooms = rand() % MAX_ROOMS + 1;
    int roomWidth, roomHeight;
    int x, y;

    srand(time(NULL));

    for (int i = 0; i < rooms; i++) {
        roomWidth = rand() % (WIDTH / 2) + 3;
        roomHeight = rand() % (HEIGHT / 2) + 3;
        x = rand() % (WIDTH - roomWidth) + 1;
        y = rand() % (HEIGHT - roomHeight) + 1;

        Rect room = {
           .topLeft = {.x = x,.y = y},
           .bottomRight = {.x = x + roomWidth - 1,.y = y + roomHeight - 1}
        };

        for (int j = room.topLeft.y; j <= room.bottomRight.y; j++) {
            for (int k = room.topLeft.x; k <= room.bottomRight.x; k++) {
                map[j][k] = '#';
            }
        }
    }

    map[player.y][player.x] = '@';
}

int main() {
    char map[HEIGHT][WIDTH];
    Point player = {.x = 1,.y = 1};

    generateDungeon(map, player);

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }

    return 0;
}