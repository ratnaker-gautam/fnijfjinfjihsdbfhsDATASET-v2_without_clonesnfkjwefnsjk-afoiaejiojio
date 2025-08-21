//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 20

typedef struct Ship {
    int x;
    int y;
    int length;
} Ship;

void draw_map(Ship *ships, int num_ships) {
    int i;
    for (i = 0; i < num_ships; i++) {
        int x = ships[i].x;
        int y = ships[i].y;
        int length = ships[i].length;
        char c = '#';
        draw_rectangle(x, y, x + length - 1, y + 1, c);
    }
}

void draw_rectangle(int x, int y, int w, int h, char c) {
    int i, j;
    for (i = x; i <= w; i++) {
        for (j = y; j <= h; j++) {
            printf("%c ", c);
        }
        printf("\n");
    }
}

int main() {
    time_t t = time(NULL);
    srand(t);

    int num_ships = 5;
    Ship ships[num_ships];

    for (int i = 0; i < num_ships; i++) {
        ships[i].x = rand() % MAX_WIDTH;
        ships[i].y = rand() % MAX_HEIGHT;
        ships[i].length = rand() % 3 + 1;
    }

    draw_map(ships, num_ships);

    return 0;
}