//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 28
#define HEIGHT 31
#define PACMAN 'O'
#define GHOST 'G'
#define WALL '#'
#define FOOD '.'
#define EMPTY ' '

char map[HEIGHT][WIDTH];
int pacman_x, pacman_y;
int ghosts[4][2];
int ghosts_dir[4];
int score;
int lives;

void init_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                map[i][j] = WALL;
            } else {
                map[i][j] = EMPTY;
            }
        }
    }

    map[14][13] = PACMAN;
    pacman_x = 14;
    pacman_y = 13;

    for (int i = 0; i < 4; i++) {
        ghosts[i][0] = rand() % (HEIGHT - 2) + 1;
        ghosts[i][1] = rand() % (WIDTH - 2) + 1;
        ghosts_dir[i] = rand() % 4;
    }

    score = 0;
    lives = 3;
}

void print_map() {
    printf("\n");
    printf("Score: %d\n", score);
    printf("Lives: %d\n", lives);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void move_pacman(int dx, int dy) {
    if (map[pacman_y + dy][pacman_x + dx] != WALL) {
        map[pacman_y][pacman_x] = EMPTY;
        pacman_x += dx;
        pacman_y += dy;
        map[pacman_y][pacman_x] = PACMAN;
    }
}

void move_ghosts() {
    for (int i = 0; i < 4; i++) {
        int dx, dy;
        switch (ghosts_dir[i]) {
            case 0: dx = -1; dy = 0; break;
            case 1: dx = 0; dy = -1; break;
            case 2: dx = 1; dy = 0; break;
            case 3: dx = 0; dy = 1; break;
        }

        if (map[ghosts[i][0] + dy][ghosts[i][1] + dx] != WALL) {
            map[ghosts[i][0]][ghosts[i][1]] = EMPTY;
            ghosts[i][0] += dy;
            ghosts[i][1] += dx;
            map[ghosts[i][0]][ghosts[i][1]] = GHOST;
        }
    }
}

void check_collisions() {
    for (int i = 0; i < 4; i++) {
        if (pacman_x == ghosts[i][1] && pacman_y == ghosts[i][0]) {
            lives--;
            init_map();
        }
    }
}

void eat_food() {
    if (map[pacman_y][pacman_x] == FOOD) {
        score++;
        map[pacman_y][pacman_x] = EMPTY;
    }
}

void play_game() {
    init_map();

    while (lives > 0) {
        print_map();

        char input;
        scanf(" %c", &input);

        switch (input) {
            case 'w': move_pacman(0, -1); break;
            case 'a': move_pacman(-1, 0); break;
            case 's': move_pacman(0, 1); break;
            case 'd': move_pacman(1, 0); break;
        }

        move_ghosts();
        check_collisions();
        eat_food();
    }

    printf("Game over!\n");
}

int main() {
    srand(time(NULL));
    play_game();
    return 0;
}