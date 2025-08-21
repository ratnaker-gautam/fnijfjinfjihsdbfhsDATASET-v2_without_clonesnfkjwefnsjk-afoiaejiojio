//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define UNIVERSE_SIZE 1000
#define MAX_STARS 1000
#define MAX_PLANETS 1000

typedef struct {
    int x, y, z;
} point3d;

typedef struct {
    point3d position;
    int type; // 0 = star, 1 = planet
    int size;
    int color;
} celestial_body;

celestial_body universe[UNIVERSE_SIZE][UNIVERSE_SIZE][UNIVERSE_SIZE];

void generate_universe() {
    srand(time(NULL));
    for (int i = 0; i < UNIVERSE_SIZE; i++) {
        for (int j = 0; j < UNIVERSE_SIZE; j++) {
            for (int k = 0; k < UNIVERSE_SIZE; k++) {
                universe[i][j][k].position.x = i;
                universe[i][j][k].position.y = j;
                universe[i][j][k].position.z = k;
                universe[i][j][k].type = rand() % 2;
                universe[i][j][k].size = rand() % 100 + 1;
                universe[i][j][k].color = rand() % 256;
            }
        }
    }
}

void print_universe() {
    for (int i = 0; i < UNIVERSE_SIZE; i++) {
        for (int j = 0; j < UNIVERSE_SIZE; j++) {
            for (int k = 0; k < UNIVERSE_SIZE; k++) {
                if (universe[i][j][k].type == 0) {
                    printf("*");
                } else if (universe[i][j][k].type == 1) {
                    printf("o");
                }
            }
        }
    }
}

int main() {
    generate_universe();
    print_universe();
    return 0;
}