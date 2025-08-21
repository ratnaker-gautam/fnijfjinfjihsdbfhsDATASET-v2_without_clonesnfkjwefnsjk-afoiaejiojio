//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define PACMAN_X 200
#define PACMAN_Y 200
#define PACMAN_SPEED 3
#define PACMAN_SIZE 20
#define LEVEL_WIDTH 800
#define LEVEL_HEIGHT 600
#define LEVEL_SPEED 1
#define LEVEL_WIDTH_STEP 20
#define LEVEL_HEIGHT_STEP 20
#define LEVEL_COLORS 10

typedef struct {
    int x;
    int y;
    int width;
    int height;
    int color;
} Level;

Level generate_level() {
    Level level = {0};
    for (int i = 0; i < LEVEL_WIDTH; i++) {
        level.x = i;
        for (int j = 0; j < LEVEL_HEIGHT; j++) {
            level.y = j;
            if (rand() % LEVEL_COLORS == 0) {
                level.color = 0;
            } else {
                level.color = 255;
            }
            level.width = 1;
            level.height = 1;
        }
    }
    return level;
}

void draw_level(Level level) {
    for (int i = 0; i < LEVEL_WIDTH; i++) {
        for (int j = 0; j < LEVEL_HEIGHT; j++) {
            if (level.x == i && level.y == j) {
                printf(" ");
            } else {
                printf("%d ", level.color);
            }
        }
        printf("\n");
    }
}

void draw_pacman(int x, int y) {
    for (int i = 0; i < PACMAN_SIZE; i++) {
        printf(" ");
    }
    for (int j = 0; j < PACMAN_SIZE; j++) {
        printf("#");
    }
    printf("\n");
}

int main() {
    Level level = generate_level();
    draw_level(level);
    draw_pacman(PACMAN_X, PACMAN_Y);
    printf("Press any key to continue...\n");
    getchar();
    return 0;
}