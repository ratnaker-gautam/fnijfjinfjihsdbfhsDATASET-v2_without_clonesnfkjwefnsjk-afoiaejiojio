//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 25
#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 5
#define BALL_RADIUS 2

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    int score;
} Player;

typedef struct {
    Point pos;
    Point vel;
} Ball;

void draw_border() {
    for (int i = 0; i < WIDTH; i++) {
        printf("#");
    }
    printf("\n");
}

void draw_paddle(Player p) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        for (int j = 0; j < PADDLE_WIDTH; j++) {
            if (p.pos.x + j >= 0 && p.pos.x + j < WIDTH && p.pos.y + i >= 0 && p.pos.y + i < HEIGHT) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void draw_ball(Ball b) {
    if (b.pos.x >= 0 && b.pos.x < WIDTH && b.pos.y >= 0 && b.pos.y < HEIGHT) {
        printf("O");
    }
}

void move_paddle(Player *p, int dir) {
    if (dir == -1 && p->pos.x > 0) {
        p->pos.x--;
    } else if (dir == 1 && p->pos.x + PADDLE_WIDTH < WIDTH) {
        p->pos.x++;
    }
}

void move_ball(Ball *b, Player *p1, Player *p2) {
    b->pos.x += b->vel.x;
    b->pos.y += b->vel.y;

    // Bounce off top or bottom
    if (b->pos.y <= 0 || b->pos.y >= HEIGHT - 1) {
        b->vel.y *= -1;
    }

    // Bounce off left or right
    if (b->pos.x <= 0) {
        p2->score++;
        b->pos.x = WIDTH / 2;
        b->pos.y = HEIGHT / 2;
        b->vel.x = -b->vel.x;
    } else if (b->pos.x >= WIDTH - 1) {
        p1->score++;
        b->pos.x = WIDTH / 2;
        b->pos.y = HEIGHT / 2;
        b->vel.x = -b->vel.x;
    }

    // Bounce off paddles
    if (b->pos.x >= p1->pos.x && b->pos.x <= p1->pos.x + PADDLE_WIDTH && b->pos.y >= p1->pos.y && b->pos.y <= p1->pos.y + PADDLE_HEIGHT) {
        b->vel.x *= -1;
    } else if (b->pos.x >= p2->pos.x && b->pos.x <= p2->pos.x + PADDLE_WIDTH && b->pos.y >= p2->pos.y && b->pos.y <= p2->pos.y + PADDLE_HEIGHT) {
        b->vel.x *= -1;
    }
}

int main() {
    srand(time(NULL));

    Player p1 = { .pos = { .x = 0, .y = HEIGHT / 2 - PADDLE_HEIGHT / 2 }, .score = 0 };
    Player p2 = { .pos = { .x = WIDTH - PADDLE_WIDTH, .y = HEIGHT / 2 - PADDLE_HEIGHT / 2 }, .score = 0 };
    Ball b = { .pos = { .x = WIDTH / 2, .y = HEIGHT / 2 }, .vel = { .x = -1, .y = 1 } };

    while (1) {
        // Draw the screen
        draw_border();
        draw_paddle(p1);
        draw_paddle(p2);
        draw_ball(b);

        // Move the ball
        move_ball(&b, &p1, &p2);

        // Move the paddles
        int dir1 = 0, dir2 = 0;

        // AI for player 2
        if (b.pos.y > p2.pos.y + PADDLE_HEIGHT / 2) {
            dir2 = 1;
        } else if (b.pos.y < p2.pos.y + PADDLE_HEIGHT / 2) {
            dir2 = -1;
        }

        move_paddle(&p1, dir1);
        move_paddle(&p2, dir2);

        // Check for game over
        if (p1.score >= 10 || p2.score >= 10) {
            printf("Game over! Player 1: %d, Player 2: %d\n", p1.score, p2.score);
            break;
        }
    }

    return 0;
}