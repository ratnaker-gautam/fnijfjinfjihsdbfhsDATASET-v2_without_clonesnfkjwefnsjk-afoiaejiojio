//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int x;
    int y;
    int width;
    int height;
} Cell;

typedef struct {
    Cell *cells;
    int num_cells;
} Board;

typedef struct {
    int x;
    int y;
} Paddle;

typedef struct {
    int x;
    int y;
    int velocity;
} Ball;

typedef struct {
    Paddle *paddles;
    int num_paddles;
} PaddleController;

typedef struct {
    Ball *balls;
    int num_balls;
} BallController;

void init_board(Board *board) {
    board->num_cells = 10;
    board->cells = malloc(sizeof(Cell) * board->num_cells);
    if (board->cells == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < board->num_cells; i++) {
        board->cells[i].x = rand() % 10;
        board->cells[i].y = rand() % 10;
        board->cells[i].width = 1;
        board->cells[i].height = 1;
    }
}

void init_paddles(PaddleController *controller) {
    controller->num_paddles = 2;
    controller->paddles = malloc(sizeof(Paddle) * controller->num_paddles);
    if (controller->paddles == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < controller->num_paddles; i++) {
        controller->paddles[i].x = rand() % 10;
        controller->paddles[i].y = 0;
    }
}

void init_balls(BallController *controller) {
    controller->num_balls = 1;
    controller->balls = malloc(sizeof(Ball) * controller->num_balls);
    if (controller->balls == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    controller->balls[0].x = 0;
    controller->balls[0].y = 0;
    controller->balls[0].velocity = 2;
}

void print_board(Board *board) {
    for (int i = 0; i < board->num_cells; i++) {
        printf("%d ", board->cells[i].x);
    }
    printf("\n");
    for (int i = 0; i < board->num_cells; i++) {
        printf("%d ", board->cells[i].y);
    }
    printf("\n");
}

void move_paddle(PaddleController *controller, int direction) {
    for (int i = 0; i < controller->num_paddles; i++) {
        if (controller->paddles[i].y < 0) {
            controller->paddles[i].y = 0;
        } else {
            if (direction == 1) {
                controller->paddles[i].y++;
            } else {
                controller->paddles[i].y--;
            }
        }
    }
}

void move_ball(BallController *controller) {
    controller->balls[0].y += controller->balls[0].velocity;
    if (controller->balls[0].y >= 10) {
        controller->balls[0].y = 10;
        controller->balls[0].velocity *= -1;
    } else if (controller->balls[0].y <= 0) {
        controller->balls[0].y = 0;
        controller->balls[0].velocity *= -1;
    }
}

int main() {
    srand(time(NULL));
    Board board;
    PaddleController paddle_controller;
    BallController ball_controller;

    init_board(&board);
    init_paddles(&paddle_controller);
    init_balls(&ball_controller);

    while (1) {
        print_board(&board);
        move_paddle(&paddle_controller, 0);
        move_ball(&ball_controller);
        usleep(10000);
    }

    return 0;
}