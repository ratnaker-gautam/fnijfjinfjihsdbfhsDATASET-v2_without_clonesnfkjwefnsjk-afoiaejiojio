//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

typedef struct {
    int x, y;
} point;

typedef enum {
    EMPTY,
    WALL,
    PLAYER,
    ENEMY,
    ITEM
} tile_type;

tile_type map[HEIGHT][WIDTH];

void generate_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j] = rand() % 10 == 0 ? WALL : EMPTY;
        }
    }
}

void print_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            switch (map[i][j]) {
                case EMPTY: printf(" "); break;
                case WALL: printf("#"); break;
                case PLAYER: printf("@"); break;
                case ENEMY: printf("E"); break;
                case ITEM: printf("$"); break;
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    generate_map();
    print_map();

    return 0;
}