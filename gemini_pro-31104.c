//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 79
#define HEIGHT 24
#define PADDLE_WIDTH 3

typedef struct {
    int x, y;
} point;

typedef struct {
    point pos;
    point vel;
} ball;

typedef struct {
    point pos;
    int score;
} player;

void draw_board(char board[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[y][x] = ' ';
        }
    }
}

void draw_ball(char board[HEIGHT][WIDTH], ball *b) {
    board[b->pos.y][b->pos.x] = '*';
}

void draw_paddle(char board[HEIGHT][WIDTH], player *p) {
    for (int y = 0; y < PADDLE_WIDTH; y++) {
        board[p->pos.y + y][p->pos.x] = '|';
    }
}

void move_ball(char board[HEIGHT][WIDTH], ball *b, player *p1, player *p2) {
    b->pos.x += b->vel.x;
    b->pos.y += b->vel.y;

    // Check if the ball has hit a wall
    if (b->pos.x < 0 || b->pos.x >= WIDTH) {
        b->vel.x = -b->vel.x;
    }
    if (b->pos.y < 0 || b->pos.y >= HEIGHT) {
        b->vel.y = -b->vel.y;
    }

    // Check if the ball has hit a paddle
    if (b->pos.x == p1->pos.x && (b->pos.y >= p1->pos.y && b->pos.y < p1->pos.y + PADDLE_WIDTH)) {
        b->vel.x = -b->vel.x;
    }
    if (b->pos.x == p2->pos.x && (b->pos.y >= p2->pos.y && b->pos.y < p2->pos.y + PADDLE_WIDTH)) {
        b->vel.x = -b->vel.x;
    }

    // Check if a player has scored
    if (b->pos.x == 0) {
        p2->score++;
        b->pos.x = WIDTH / 2;
        b->pos.y = HEIGHT / 2;
    }
    if (b->pos.x == WIDTH - 1) {
        p1->score++;
        b->pos.x = WIDTH / 2;
        b->pos.y = HEIGHT / 2;
    }
}

void move_paddle(player *p, int dir) {
    if (dir == 'w' && p->pos.y > 0) {
        p->pos.y--;
    }
    if (dir == 's' && p->pos.y < HEIGHT - PADDLE_WIDTH) {
        p->pos.y++;
    }
}

void ai_move_paddle(char board[HEIGHT][WIDTH], player *p, ball *b) {
    int target_y = b->pos.y - PADDLE_WIDTH / 2;

    if (p->pos.y < target_y) {
        p->pos.y++;
    } else if (p->pos.y > target_y) {
        p->pos.y--;
    }
}

int main() {
    srand(time(NULL));

    char board[HEIGHT][WIDTH];
    ball b = { .pos = { .x = WIDTH / 2, .y = HEIGHT / 2 }, .vel = { .x = -1, .y = 1 } };
    player p1 = { .pos = { .x = 0, .y = HEIGHT / 2 }, .score = 0 };
    player p2 = { .pos = { .x = WIDTH - 1, .y = HEIGHT / 2 }, .score = 0 };

    while (1) {
        draw_board(board);
        draw_ball(board, &b);
        draw_paddle(board, &p1);
        draw_paddle(board, &p2);

        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                printf("%c", board[y][x]);
            }
            printf("\n");
        }

        move_ball(board, &b, &p1, &p2);
        ai_move_paddle(board, &p2, &b);

        if (getchar() == 'q') {
            break;
        }
    }

    return 0;
}