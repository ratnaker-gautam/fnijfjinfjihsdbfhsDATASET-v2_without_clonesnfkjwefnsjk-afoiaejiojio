//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
    int score;
} player;

player player1 = {100, 100, 0, 0, 0};
player player2 = {300, 100, 0, 0, 0};

void draw_paddle(int x, int y, int width, int height) {
    printf("*");
    printf("\n");
}

void draw_ball(int x, int y) {
    printf("O");
    printf("\n");
}

void move_ball(int x, int y, int dx, int dy) {
    x += dx;
    y += dy;
    printf("B %d %d\n", x, y);
}

void update_paddle(player *paddle, int x, int y, int dx, int dy) {
    paddle->x += dx;
    paddle->y += dy;
}

void move_paddle(player *paddle, int x, int y, int dx, int dy) {
    if (paddle->x + dx < 0 || paddle->x + dx > 200) {
        dx = -dx;
    }
    if (paddle->y + dy < 0 || paddle->y + dy > 200) {
        dy = -dy;
    }
    paddle->dx = dx;
    paddle->dy = dy;
}

void check_collision(player *p1, player *p2, int x, int y, int dx, int dy) {
    if (x + dx < p1->x || x + dx > p1->x + 20 || y + dy < p1->y || y + dy > p1->y + 20) {
        p1->score++;
    }
    if (x + dx < p2->x || x + dx > p2->x + 20 || y + dy < p2->y || y + dy > p2->y + 20) {
        p2->score++;
    }
}

void play_game() {
    int x, y;
    int dx, dy;
    int p1_score = 0;
    int p2_score = 0;
    int game_over = 0;

    printf("Welcome to Pong!\n");
    printf("Player 1 paddle: (x,y,dx,dy)\n");
    printf("Player 2 paddle: (x,y,dx,dy)\n");
    printf("Balls: (x,y,dx,dy)\n");
    printf("Score: %d - %d\n", p1_score, p2_score);

    while (game_over == 0) {
        x = player1.x;
        y = player1.y;
        dx = player1.dx;
        dy = player1.dy;
        move_ball(x, y, dx, dy);
        move_paddle(&player1, x, y, dx, dy);
        move_paddle(&player2, x, y, dx, dy);
        check_collision(&player1, &player2, x, y, dx, dy);
        check_collision(&player2, &player1, x, y, dx, dy);

        if (x < 0 || x > 200 || y < 0 || y > 200) {
            game_over = 1;
            printf("Game Over\n");
        }
        if (p1_score == 10 || p2_score == 10) {
            game_over = 1;
            printf("Player %d wins!\n", p1_score > p2_score? 1 : 2);
        }

        printf("Score: %d - %d\n", p1_score, p2_score);
        printf("Balls: (x,y,dx,dy)\n");
        printf("Player 1 paddle: (x,y,dx,dy)\n");
        printf("Player 2 paddle: (x,y,dx,dy)\n");
        printf("-------------------------------------\n");
    }
}

int main() {
    srand(time(0));

    while (1) {
        play_game();
    }
    return 0;
}