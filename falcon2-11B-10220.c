//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 800
#define HEIGHT 600

#define PIXEL_SIZE 5
#define PIXEL_OFFSET 4

#define GHOST_VEL 5
#define P_VEL 1

#define GHOST_ACC 0.8
#define P_ACC 0.3

#define P_EAT 2
#define GHOST_EAT 3
#define P_DEATH 4
#define GHOST_DEATH 5

#define GHOST_COUNT 4
#define P_COUNT 1

void draw_ghost(int x, int y) {
    for (int i = 0; i < PIXEL_SIZE; i++) {
        printf("^");
    }
}

void draw_pacman(int x, int y) {
    for (int i = 0; i < PIXEL_SIZE; i++) {
        printf("o");
    }
}

void move_ghosts() {
    srand(time(0));

    for (int i = 0; i < GHOST_COUNT; i++) {
        int x = rand() % (WIDTH / PIXEL_SIZE) * PIXEL_SIZE;
        int y = rand() % (HEIGHT / PIXEL_SIZE) * PIXEL_SIZE;
        printf("%d, %d\n", x, y);
        draw_ghost(x, y);
    }
}

void move_pacman() {
    int x = (rand() % (WIDTH / PIXEL_SIZE)) * PIXEL_SIZE + PIXEL_OFFSET;
    int y = (rand() % (HEIGHT / PIXEL_SIZE)) * PIXEL_SIZE + PIXEL_OFFSET;
    printf("P: %d, %d\n", x, y);
    draw_pacman(x, y);
}

void eat_pellets() {
    srand(time(0));

    for (int i = 0; i < P_COUNT; i++) {
        int x = rand() % (WIDTH / PIXEL_SIZE) * PIXEL_SIZE;
        int y = rand() % (HEIGHT / PIXEL_SIZE) * PIXEL_SIZE;
        printf("%d, %d\n", x, y);
        draw_ghost(x, y);
    }
}

void main() {
    move_ghosts();
    move_pacman();
    eat_pellets();
}