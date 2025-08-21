//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Board dimensions
#define BOARD_SIZE 20
#define PATH_LENGTH (BOARD_SIZE*BOARD_SIZE)
#define SCALE 5
#define DEFAULT_SPEED 1
#define MAX_SPEED 4

// Board representation
char board[BOARD_SIZE][BOARD_SIZE] = {0};
int ghost_location[PATH_LENGTH];
int pacman_location[PATH_LENGTH];
int ghost_direction[PATH_LENGTH];
int pacman_direction[PATH_LENGTH];
int turn = 0;

// Move functions
void move_ghost(int index, int direction) {
    ghost_location[index] += direction;
    if (ghost_location[index] < 0 || ghost_location[index] >= PATH_LENGTH) {
        ghost_direction[index] = -ghost_direction[index];
    }
}

void move_pacman(int index, int direction) {
    pacman_location[index] += direction;
    if (pacman_location[index] < 0 || pacman_location[index] >= PATH_LENGTH) {
        pacman_direction[index] = -pacman_direction[index];
    }
}

// Update functions
void update_ghost(int index) {
    int speed = DEFAULT_SPEED;
    if (turn % 10 == 0) {
        speed = turn % (MAX_SPEED + 1);
    }
    ghost_direction[index] = (speed - ghost_location[index] % speed) % speed;
    ghost_location[index] += ghost_direction[index];
}

void update_pacman(int index) {
    int speed = DEFAULT_SPEED;
    if (turn % 10 == 0) {
        speed = turn % (MAX_SPEED + 1);
    }
    pacman_direction[index] = (speed - pacman_location[index] % speed) % speed;
    pacman_location[index] += pacman_direction[index];
}

// Check if a point is reachable
int is_reachable(int index, int direction) {
    int x = pacman_location[index];
    int y = pacman_direction[index];
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (x == i && y == j) {
                return 1;
            }
        }
    }
    return 0;
}

// Main loop
void main() {
    int i, j;
    for (i = 0; i < PATH_LENGTH; i++) {
        ghost_direction[i] = 1;
        pacman_direction[i] = 1;
    }
    srand(time(NULL));
    int eaten_pacman = 0;
    while (eaten_pacman == 0) {
        for (i = 0; i < BOARD_SIZE; i++) {
            for (j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] == 0) {
                    move_pacman(i * BOARD_SIZE + j, 1);
                } else {
                    move_pacman(i * BOARD_SIZE + j, -1);
                }
            }
        }
        for (i = 0; i < PATH_LENGTH; i++) {
            update_pacman(i);
        }
        for (i = 0; i < PATH_LENGTH; i++) {
            update_ghost(i);
        }
        for (i = 0; i < PATH_LENGTH; i++) {
            if (is_reachable(i, 1) && board[pacman_location[i] / BOARD_SIZE][pacman_location[i] % BOARD_SIZE] == 1) {
                eaten_pacman = 1;
                break;
            }
        }
        if (eaten_pacman == 1) {
            break;
        }
        turn++;
    }
    printf("Game Over\n");
    for (i = 0; i < PATH_LENGTH; i++) {
        printf("%d ", ghost_location[i]);
    }
    printf("\n");
    for (i = 0; i < PATH_LENGTH; i++) {
        printf("%d ", pacman_location[i]);
    }
    printf("\n");
}