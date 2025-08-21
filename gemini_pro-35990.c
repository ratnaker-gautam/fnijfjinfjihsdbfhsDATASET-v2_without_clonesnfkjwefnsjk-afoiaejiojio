//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define PADDLE_WIDTH 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int vel_x, vel_y;
} Ball;

typedef struct {
    Position pos;
    int score;
} Player;

void draw_field(char field[][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            field[i][j] = ' ';
        }
    }
    for (int i = 0; i < WIDTH; i++) {
        field[0][i] = '=';
        field[HEIGHT - 1][i] = '=';
    }
    for (int i = 0; i < HEIGHT; i++) {
        field[i][0] = '|';
        field[i][WIDTH - 1] = '|';
    }
}

void draw_paddle(char field[][WIDTH], Player player) {
    for (int i = player.pos.y; i < player.pos.y + PADDLE_WIDTH; i++) {
        field[i][player.pos.x] = '|';
    }
}

void draw_ball(char field[][WIDTH], Ball ball) {
    field[ball.pos.y][ball.pos.x] = 'o';
}

void update_ball(Ball *ball, Player players[]) {
    ball->pos.x += ball->vel_x;
    ball->pos.y += ball->vel_y;
    if (ball->pos.y < 1 || ball->pos.y > HEIGHT - 2) {
        ball->vel_y *= -1;
    }
    if (ball->pos.x < 1 || ball->pos.x > WIDTH - 2) {
        ball->vel_x *= -1;
    }
    for (int i = 0; i < 2; i++) {
        if (ball->pos.x == players[i].pos.x + 1 && ball->pos.y >= players[i].pos.y && ball->pos.y < players[i].pos.y + PADDLE_WIDTH) {
            ball->vel_x *= -1;
            ball->vel_y += (ball->pos.y - (players[i].pos.y + PADDLE_WIDTH / 2)) / (PADDLE_WIDTH / 2);
        }
    }
}

void update_players(Player players[], char input) {
    if (input == 'w') {
        players[0].pos.y--;
    } else if (input == 's') {
        players[0].pos.y++;
    }
    if (input == 'o') {
        players[1].pos.y--;
    } else if (input == 'l') {
        players[1].pos.y++;
    }
    for (int i = 0; i < 2; i++) {
        if (players[i].pos.y < 1) {
            players[i].pos.y = 1;
        } else if (players[i].pos.y > HEIGHT - PADDLE_WIDTH - 1) {
            players[i].pos.y = HEIGHT - PADDLE_WIDTH - 1;
        }
    }
}

int main() {
    srand(time(NULL));
    char field[HEIGHT][WIDTH];
    Player players[] = {{1, HEIGHT / 2 - PADDLE_WIDTH / 2}, {WIDTH - 2, HEIGHT / 2 - PADDLE_WIDTH / 2}};
    Ball ball = {(WIDTH - 1) / 2, (HEIGHT - 1) / 2, -1, 1};
    int running = 1;
    char input = ' ';
    while (running) {
        draw_field(field);
        draw_paddle(field, players[0]);
        draw_paddle(field, players[1]);
        draw_ball(field, ball);
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                putchar(field[i][j]);
            }
            putchar('\n');
        }
        update_ball(&ball, players);
        if (ball.pos.x == 1) {
            players[1].score++;
            ball.pos.x = (WIDTH - 1) / 2;
            ball.pos.y = (HEIGHT - 1) / 2;
            ball.vel_x = -1;
            ball.vel_y = 1;
        } else if (ball.pos.x == WIDTH - 2) {
            players[0].score++;
            ball.pos.x = (WIDTH - 1) / 2;
            ball.pos.y = (HEIGHT - 1) / 2;
            ball.vel_x = 1;
            ball.vel_y = 1;
        }
        update_players(players, input);
        input = getchar();
        if (input == 'q') {
            running = 0;
        }
    }
    return 0;
}