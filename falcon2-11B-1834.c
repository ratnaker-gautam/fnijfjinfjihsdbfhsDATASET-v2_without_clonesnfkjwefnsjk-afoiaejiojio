//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// constants
#define ROWS 20
#define COLS 20
#define BALL_RADIUS 3

// structures
typedef struct {
    int x;
    int y;
    int velocity[2];
} Ball;

typedef struct {
    int x;
    int y;
    int velocity[2];
} Player;

// global variables
Ball ball;
Player player;
Player computer;

// functions
void initialize_game();
void update_ball();
void update_players();
void draw_game();
void move_player(Player* player);

int main() {
    initialize_game();
    while (1) {
        update_ball();
        update_players();
        move_player(&computer);
        draw_game();
        usleep(10000);
    }
    return 0;
}

void initialize_game() {
    // initialize ball
    ball.x = 10;
    ball.y = 10;
    ball.velocity[0] = 0;
    ball.velocity[1] = 0;

    // initialize players
    player.x = 10;
    player.y = 10;
    player.velocity[0] = 0;
    player.velocity[1] = 0;

    computer.x = 10;
    computer.y = 10;
    computer.velocity[0] = 0;
    computer.velocity[1] = 0;
}

void update_ball() {
    // update ball position and velocity
    ball.x += ball.velocity[0];
    ball.y += ball.velocity[1];
    if (ball.x < 0 || ball.x > ROWS - 1 || ball.y < 0 || ball.y > COLS - 1) {
        ball.velocity[0] = -ball.velocity[0];
    }
}

void update_players() {
    // update player positions and velocities
    move_player(&player);
    move_player(&computer);
}

void move_player(Player* player) {
    // player moves up and down
    if (player->y < ROWS - 1) {
        player->y++;
        player->velocity[1] = -1;
    } else if (player->y > 0) {
        player->y--;
        player->velocity[1] = 1;
    }
}

void draw_game() {
    // draw game board
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (i == ball.y && j == ball.x) {
                printf("O");
            } else if (i == player.y && j == player.x) {
                printf("X");
            } else if (i == computer.y && j == computer.x) {
                printf("O");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}