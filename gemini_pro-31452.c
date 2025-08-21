//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: minimalist
#include <stdlib.h>
#include <stdio.h>
#include <termios.h>
#include <unistd.h>

#define WIDTH 28
#define HEIGHT 31
#define MAP_SIZE (WIDTH * HEIGHT)

enum direction {
    UP,
    DOWN,
    LEFT,
    RIGHT,
};

struct point {
    int x, y;
};

struct map {
    char data[MAP_SIZE];
    struct point pac_man;
    struct point ghosts[4];
    int score;
    int lives;
};

void init_map(struct map *map)
{
    int i;

    for (i = 0; i < MAP_SIZE; i++) {
        map->data[i] = ' ';
    }

    map->pac_man.x = WIDTH / 2;
    map->pac_man.y = HEIGHT / 2;

    for (i = 0; i < 4; i++) {
        map->ghosts[i].x = rand() % WIDTH;
        map->ghosts[i].y = rand() % HEIGHT;
    }

    map->score = 0;
    map->lives = 3;
}

void print_map(struct map *map)
{
    int i;

    for (i = 0; i < MAP_SIZE; i++) {
        if (i % WIDTH == 0) {
            printf("\n");
        }
        printf("%c", map->data[i]);
    }
    printf("\nScore: %d\nLives: %d\n", map->score, map->lives);
}

void move_pac_man(struct map *map, enum direction direction)
{
    switch (direction) {
    case UP:
        if (map->pac_man.y > 0 && map->data[map->pac_man.y - WIDTH] != '#') {
            map->pac_man.y--;
        }
        break;
    case DOWN:
        if (map->pac_man.y < HEIGHT - 1 && map->data[map->pac_man.y + WIDTH] != '#') {
            map->pac_man.y++;
        }
        break;
    case LEFT:
        if (map->pac_man.x > 0 && map->data[map->pac_man.y - 1] != '#') {
            map->pac_man.x--;
        }
        break;
    case RIGHT:
        if (map->pac_man.x < WIDTH - 1 && map->data[map->pac_man.y + 1] != '#') {
            map->pac_man.x++;
        }
        break;
    }
}

void move_ghosts(struct map *map)
{
    int i;

    for (i = 0; i < 4; i++) {
        enum direction direction;

        direction = rand() % 4;
        move_pac_man(map, direction);
    }
}

int main()
{
    struct map map;
    char input;
    int running = 1;

    init_map(&map);

    while (running) {
        print_map(&map);

        input = getchar();

        switch (input) {
        case 'w':
            move_pac_man(&map, UP);
            break;
        case 's':
            move_pac_man(&map, DOWN);
            break;
        case 'a':
            move_pac_man(&map, LEFT);
            break;
        case 'd':
            move_pac_man(&map, RIGHT);
            break;
        case 'q':
            running = 0;
            break;
        }

        move_ghosts(&map);
    }

    return 0;
}