//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROBOTS 10
#define BOARD_SIZE 10
#define NUM_MOVES 10

enum Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

enum Color {
    RED,
    BLUE
};

struct Robot {
    int x;
    int y;
    enum Direction dir;
    enum Color color;
};

void initBoard(struct Robot *board) {
    for (int i = 0; i < NUM_ROBOTS; i++) {
        board[i].x = rand() % BOARD_SIZE;
        board[i].y = rand() % BOARD_SIZE;
        board[i].dir = rand() % 4;
        board[i].color = rand() % 2? RED : BLUE;
    }
}

void printBoard(struct Robot *board) {
    for (int i = 0; i < NUM_ROBOTS; i++) {
        if (board[i].color == RED) {
            printf("R");
        } else {
            printf("B");
        }
    }
    printf("\n");
}

void moveRobot(struct Robot *robot) {
    switch (robot->dir) {
        case UP:
            if (robot->y > 0 &&!(robot->color == RED && (robot->x % 2 == 1))) {
                robot->y--;
            }
            break;
        case DOWN:
            if (robot->y < BOARD_SIZE - 1 &&!(robot->color == BLUE && (robot->x % 2 == 1))) {
                robot->y++;
            }
            break;
        case LEFT:
            if (robot->x > 0 &&!(robot->color == BLUE && (robot->y % 2 == 1))) {
                robot->x--;
            }
            break;
        case RIGHT:
            if (robot->x < BOARD_SIZE - 1 &&!(robot->color == RED && (robot->y % 2 == 1))) {
                robot->x++;
            }
            break;
    }
}

int main() {
    srand(time(NULL));

    struct Robot board[NUM_ROBOTS];
    initBoard(board);

    for (int i = 0; i < NUM_MOVES; i++) {
        printBoard(board);

        for (int j = 0; j < NUM_ROBOTS; j++) {
            moveRobot(&board[j]);
        }
    }

    return 0;
}