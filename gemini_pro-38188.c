//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: paranoid
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 28
#define HEIGHT 31
#define PAC_SIZE 4
#define GHOST_SIZE 2
#define FOOD_SIZE 1
#ifndef FOOD_COUNT
#define FOOD_COUNT 100
#endif
#define GHOST_COUNT 4

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    int dir;
} Pacman;

typedef struct {
    Point pos;
    int dir;
    int target_x, target_y;
} Ghost;

char map[HEIGHT][WIDTH];
Pacman pacman;
Ghost ghosts[GHOST_COUNT];
int food_count;
Point food[FOOD_COUNT];

void init_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                map[i][j] = '#';
            } else {
                map[i][j] = ' ';
            }
        }
    }
}

void place_food() {
    for (int i = 0; i < FOOD_COUNT; i++) {
        do {
            food[i].x = rand() % (WIDTH - 2) + 1;
            food[i].y = rand() % (HEIGHT - 2) + 1;
        } while (map[food[i].y][food[i].x] != ' ');
        map[food[i].y][food[i].x] = '*';
    }
}

void init_pacman() {
    pacman.pos.x = WIDTH / 2;
    pacman.pos.y = HEIGHT / 2;
    pacman.dir = 0;
}

void init_ghosts() {
    for (int i = 0; i < GHOST_COUNT; i++) {
        ghosts[i].pos.x = rand() % (WIDTH - 2) + 1;
        ghosts[i].pos.y = rand() % (HEIGHT - 2) + 1;
        ghosts[i].dir = rand() % 4;
        ghosts[i].target_x = pacman.pos.x;
        ghosts[i].target_y = pacman.pos.y;
    }
}

void move_pacman() {
    int dx[] = {0, 1, 0, -1};
    int dy[] = {-1, 0, 1, 0};
    pacman.pos.x += dx[pacman.dir];
    pacman.pos.y += dy[pacman.dir];
    if (map[pacman.pos.y][pacman.pos.x] == '#') {
        pacman.pos.x -= dx[pacman.dir];
        pacman.pos.y -= dy[pacman.dir];
    }
}

void move_ghosts() {
    for (int i = 0; i < GHOST_COUNT; i++) {
        int dx[] = {0, 1, 0, -1};
        int dy[] = {-1, 0, 1, 0};
        int min_dist = HEIGHT * WIDTH;
        int next_dir = -1;
        for (int j = 0; j < 4; j++) {
            int next_x = ghosts[i].pos.x + dx[j];
            int next_y = ghosts[i].pos.y + dy[j];
            if (map[next_y][next_x] != '#' && (next_x - pacman.pos.x) * (next_x - pacman.pos.x) + (next_y - pacman.pos.y) * (next_y - pacman.pos.y) < min_dist) {
                min_dist = (next_x - pacman.pos.x) * (next_x - pacman.pos.x) + (next_y - pacman.pos.y) * (next_y - pacman.pos.y);
                next_dir = j;
            }
        }
        if (next_dir != -1) {
            ghosts[i].pos.x += dx[next_dir];
            ghosts[i].pos.y += dy[next_dir];
            ghosts[i].dir = next_dir;
        }
    }
}

void check_collisions() {
    for (int i = 0; i < GHOST_COUNT; i++) {
        if (ghosts[i].pos.x == pacman.pos.x && ghosts[i].pos.y == pacman.pos.y) {
            printf("Game over!\n");
            exit(0);
        }
    }
    for (int i = 0; i < FOOD_COUNT; i++) {
        if (food[i].x == pacman.pos.x && food[i].y == pacman.pos.y) {
            map[food[i].y][food[i].x] = ' ';
            food_count--;
        }
    }
}

void draw_map() {
    system("cls");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == pacman.pos.y && j == pacman.pos.x) {
                printf("%c", "O"[(pacman.dir + 2) % 4]);
            } else if (i == ghosts[0].pos.y && j == ghosts[0].pos.x) {
                printf("R");
            } else if (i == ghosts[1].pos.y && j == ghosts[1].pos.x) {
                printf("B");
            } else if (i == ghosts[2].pos.y && j == ghosts[2].pos.x) {
                printf("Y");
            } else if (i == ghosts[3].pos.y && j == ghosts[3].pos.x) {
                printf("P");
            } else {
                printf("%c", map[i][j]);
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_map();
    place_food();
    init_pacman();
    init_ghosts();
    while (food_count > 0) {
        draw_map();
        move_pacman();
        move_ghosts();
        check_collisions();
    }
    printf("Congratulations! You win!\n");
    return 0;
}