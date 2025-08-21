//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: systematic
#include <stdio.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10
#define PX_SIZE 5

typedef struct {
    int x;
    int y;
    bool occupied;
} Point;

typedef struct {
    Point start;
    Point end;
    bool direction;
} Pacman;

void move(Pacman* pacman, bool isForward);
void draw(Pacman* pacman);
void drawGhost(Pacman* pacman);

int main() {
    Point pacmanPos = {0, 0};
    Point ghostPos = {5, 5};

    Pacman pacman = {pacmanPos, ghostPos, true};

    move(&pacman, true);
    draw(&pacman);
    drawGhost(&pacman);

    return 0;
}

void move(Pacman* pacman, bool isForward) {
    if (pacman->direction && isForward) {
        if (pacman->end.x > WIDTH - PX_SIZE) {
            pacman->end.x = WIDTH - PX_SIZE;
            pacman->end.y = pacman->end.y;
        } else if (pacman->end.y > HEIGHT - PX_SIZE) {
            pacman->end.y = HEIGHT - PX_SIZE;
            pacman->end.x = pacman->end.x;
        } else {
            pacman->end.x += PX_SIZE;
            pacman->end.y += PX_SIZE;
        }
    }
}

void draw(Pacman* pacman) {
    printf(" # ");
    for (int x = 0; x < WIDTH; x++) {
        if (pacman->start.x == x) {
            printf("@ ");
        } else {
            printf("  ");
        }
    }
    printf("\n");
    printf(" # ");
    for (int y = 0; y < HEIGHT; y++) {
        if (pacman->start.y == y) {
            printf("@ ");
        } else {
            printf("  ");
        }
    }
    printf("\n");
    printf(" # ");
    for (int x = 0; x < WIDTH; x++) {
        if (pacman->end.x == x) {
            printf("@ ");
        } else {
            printf("  ");
        }
    }
    printf("\n");
}

void drawGhost(Pacman* pacman) {
    printf(" # ");
    for (int x = 0; x < WIDTH; x++) {
        if (pacman->end.x == x) {
            printf("@ ");
        } else {
            printf("  ");
        }
    }
    printf("\n");
    printf(" # ");
    for (int y = 0; y < HEIGHT; y++) {
        if (pacman->end.y == y) {
            printf("@ ");
        } else {
            printf("  ");
        }
    }
    printf("\n");
}