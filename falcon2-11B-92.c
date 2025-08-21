//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 640
#define HEIGHT 480
#define PACMAN_SIZE 20
#define PILL_SIZE 10
#define WALL_SIZE 20
#define WALL_PADDING 10
#define WALL_COUNT 5
#define PILL_COUNT 10
#define PADDING 10

typedef struct {
    int x;
    int y;
} Coord;

typedef struct {
    int width;
    int height;
    int x;
    int y;
    int size;
    int color;
    int state;
} Pacman;

typedef struct {
    int x;
    int y;
    int size;
    int color;
    int state;
} Pill;

typedef struct {
    int x;
    int y;
    int size;
    int color;
    int state;
} Wall;

void init(Pacman *pacman) {
    pacman->width = WIDTH;
    pacman->height = HEIGHT;
    pacman->x = (WIDTH - pacman->width) / 2;
    pacman->y = (HEIGHT - pacman->height) / 2;
    pacman->size = PACMAN_SIZE;
    pacman->color = 0x00ff00;
    pacman->state = 0;
}

void move_pacman(Pacman *pacman, Coord *coord) {
    pacman->x += coord->x;
    pacman->y += coord->y;
}

void draw_pacman(Pacman *pacman) {
    int x = pacman->x;
    int y = pacman->y;

    if (x < 0) x = 0;
    if (x >= WIDTH) x = WIDTH - 1;
    if (y < 0) y = 0;
    if (y >= HEIGHT) y = HEIGHT - 1;

    for (int i = 0; i < pacman->height; i++) {
        for (int j = 0; j < pacman->width; j++) {
            if (i == pacman->y && j == pacman->x) {
                printf("%c", 0x00ff00);
            } else {
                printf("%c", 0x000000);
            }
        }
        printf("\n");
    }
}

void draw_pills(Pill *pills, int count) {
    int x = WIDTH / 2;
    int y = HEIGHT / 2;

    for (int i = 0; i < count; i++) {
        int size = PILL_SIZE;
        int color = 0xff0000;
        int state = 0;

        for (int j = 0; j < size; j++) {
            if (i == 0) {
                x -= PADDING;
            } else if (i == count - 1) {
                x += PADDING;
            }

            if (x < 0) x = 0;
            if (x >= WIDTH) x = WIDTH - 1;
            if (y < 0) y = 0;
            if (y >= HEIGHT) y = HEIGHT - 1;

            printf("%c", color);
        }
        printf("\n");
    }
}

void draw_walls(Wall *walls, int count) {
    int x = WIDTH / 2;
    int y = HEIGHT / 2;

    for (int i = 0; i < count; i++) {
        int size = WALL_SIZE;
        int color = 0x000000;
        int state = 0;

        for (int j = 0; j < size; j++) {
            if (i == 0) {
                y -= WALL_PADDING;
            } else if (i == count - 1) {
                y += WALL_PADDING;
            }

            if (y < 0) y = 0;
            if (y >= HEIGHT) y = HEIGHT - 1;
            if (x < 0) x = 0;
            if (x >= WIDTH) x = WIDTH - 1;

            printf("%c", color);
        }
        printf("\n");
    }
}

int main() {
    srand(time(0));

    Pacman pacman;
    init(&pacman);

    Pill pill[PILL_COUNT];
    for (int i = 0; i < PILL_COUNT; i++) {
        pill[i].x = rand() % (WIDTH - PILL_SIZE + 1);
        pill[i].y = rand() % (HEIGHT - PILL_SIZE + 1);
        pill[i].size = PILL_SIZE;
        pill[i].color = 0xff0000;
        pill[i].state = 0;
    }

    Wall wall[WALL_COUNT];
    for (int i = 0; i < WALL_COUNT; i++) {
        wall[i].x = rand() % (WIDTH - WALL_SIZE + 1);
        wall[i].y = rand() % (HEIGHT - WALL_SIZE + 1);
        wall[i].size = WALL_SIZE;
        wall[i].color = 0x000000;
        wall[i].state = 0;
    }

    Coord pacman_coord;
    pacman_coord.x = pacman.x;
    pacman_coord.y = pacman.y;

    Coord pill_coord[PILL_COUNT];
    for (int i = 0; i < PILL_COUNT; i++) {
        pill_coord[i].x = pill[i].x;
        pill_coord[i].y = pill[i].y;
    }

    Coord wall_coord[WALL_COUNT];
    for (int i = 0; i < WALL_COUNT; i++) {
        wall_coord[i].x = wall[i].x;
        wall_coord[i].y = wall[i].y;
    }

    while (1) {
        printf("Press any key to move Pacman.\n");
        getchar();

        move_pacman(&pacman, &pacman_coord);

        draw_pacman(&pacman);
        draw_pills(pill, PILL_COUNT);
        draw_walls(wall, WALL_COUNT);

        printf("Score: %d\n", 0);
    }

    return 0;
}