//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

#define PAC_MAN_SIZE 5
#define PAC_MAN_SPEED 2

#define FOOD_SIZE 3
#define FOOD_AMOUNT 10

int map[MAP_HEIGHT][MAP_WIDTH];
int pacman_x, pacman_y;
int food_amount = FOOD_AMOUNT;
int food_x, food_y;

void initialize_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = 0;
        }
    }
    map[pacman_x][pacman_y] = 1;
    map[food_x][food_y] = 2;
}

void draw_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            switch (map[i][j]) {
                case 0:
                    printf(" ");
                    break;
                case 1:
                    printf("O");
                    break;
                case 2:
                    printf("F");
                    break;
            }
        }
        printf("\n");
    }
}

void move_pacman(int dx, int dy) {
    pacman_x += dx;
    pacman_y += dy;
    if (pacman_x < 0 || pacman_x >= MAP_WIDTH) {
        pacman_x = -1;
    }
    if (pacman_y < 0 || pacman_y >= MAP_HEIGHT) {
        pacman_y = -1;
    }
    map[pacman_x][pacman_y] = 1;
}

void eat_food() {
    if (map[food_x][food_y] == 2) {
        food_amount--;
        map[food_x][food_y] = 0;
    }
}

void main() {
    initialize_map();

    int direction = 0;
    int speed = PAC_MAN_SPEED;

    while (food_amount > 0) {
        draw_map();

        switch (direction) {
            case 0:
                move_pacman(speed, 0);
                break;
            case 1:
                move_pacman(0, speed);
                break;
            case 2:
                move_pacman(-speed, 0);
                break;
            case 3:
                move_pacman(0, -speed);
                break;
        }

        eat_food();

        if (speed > 1) {
            speed--;
        }

        if (food_amount == 0) {
            printf("You Win!");
        }
    }

    printf("Game Over!");
}