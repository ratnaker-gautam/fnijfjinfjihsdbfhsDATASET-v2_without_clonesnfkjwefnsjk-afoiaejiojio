//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_PADDLE_LENGTH 100
#define MAX_BALL_SPEED 5
#define MAX_GAME_TIME 3000
#define MAX_PADDLE_MOVEMENT 1000

typedef struct {
    int x;
    int y;
    int speed_x;
    int speed_y;
    int length;
    int color;
} ball_t;

typedef struct {
    int x;
    int y;
    int movement_x;
    int movement_y;
    int color;
} paddle_t;

typedef struct {
    ball_t ball;
    paddle_t paddle1;
    paddle_t paddle2;
    int game_time;
} game_t;

int rand_int(int min, int max) {
    return min + rand() % (max - min + 1);
}

void init_ball(game_t* game) {
    srand(time(NULL));
    game->ball.x = rand_int(-MAX_PADDLE_LENGTH, MAX_PADDLE_LENGTH);
    game->ball.y = rand_int(-MAX_PADDLE_LENGTH, MAX_PADDLE_LENGTH);
    game->ball.speed_x = rand_int(-MAX_BALL_SPEED, MAX_BALL_SPEED);
    game->ball.speed_y = rand_int(-MAX_BALL_SPEED, MAX_BALL_SPEED);
    game->ball.length = 1;
    game->ball.color = 1;
}

void init_paddles(game_t* game) {
    game->paddle1.x = rand_int(-MAX_PADDLE_LENGTH, MAX_PADDLE_LENGTH);
    game->paddle1.y = rand_int(-MAX_PADDLE_LENGTH, MAX_PADDLE_LENGTH);
    game->paddle1.movement_x = 0;
    game->paddle1.movement_y = 0;
    game->paddle1.color = 0;
    game->paddle2.x = rand_int(-MAX_PADDLE_LENGTH, MAX_PADDLE_LENGTH);
    game->paddle2.y = rand_int(-MAX_PADDLE_LENGTH, MAX_PADDLE_LENGTH);
    game->paddle2.movement_x = 0;
    game->paddle2.movement_y = 0;
    game->paddle2.color = 1;
}

void update_ball(game_t* game) {
    game->ball.x += game->ball.speed_x;
    game->ball.y += game->ball.speed_y;
    if (game->ball.x < -game->ball.length || game->ball.x > game->ball.length) {
        game->ball.speed_x *= -1;
    }
    if (game->ball.y < -game->ball.length || game->ball.y > game->ball.length) {
        game->ball.speed_y *= -1;
    }
    if (game->ball.y < 0) {
        game->ball.speed_y *= -1;
    }
}

void update_paddle1(game_t* game) {
    if (game->paddle1.movement_x > MAX_PADDLE_MOVEMENT) {
        game->paddle1.movement_x = MAX_PADDLE_MOVEMENT;
    }
    if (game->paddle1.movement_x < -MAX_PADDLE_MOVEMENT) {
        game->paddle1.movement_x = -MAX_PADDLE_MOVEMENT;
    }
    if (game->paddle1.movement_y > MAX_PADDLE_MOVEMENT) {
        game->paddle1.movement_y = MAX_PADDLE_MOVEMENT;
    }
    if (game->paddle1.movement_y < -MAX_PADDLE_MOVEMENT) {
        game->paddle1.movement_y = -MAX_PADDLE_MOVEMENT;
    }
    game->paddle1.x += game->paddle1.movement_x;
    game->paddle1.y += game->paddle1.movement_y;
}

void update_paddle2(game_t* game) {
    if (game->paddle2.movement_x > MAX_PADDLE_MOVEMENT) {
        game->paddle2.movement_x = MAX_PADDLE_MOVEMENT;
    }
    if (game->paddle2.movement_x < -MAX_PADDLE_MOVEMENT) {
        game->paddle2.movement_x = -MAX_PADDLE_MOVEMENT;
    }
    if (game->paddle2.movement_y > MAX_PADDLE_MOVEMENT) {
        game->paddle2.movement_y = MAX_PADDLE_MOVEMENT;
    }
    if (game->paddle2.movement_y < -MAX_PADDLE_MOVEMENT) {
        game->paddle2.movement_y = -MAX_PADDLE_MOVEMENT;
    }
    game->paddle2.x += game->paddle2.movement_x;
    game->paddle2.y += game->paddle2.movement_y;
}

void draw_paddle(paddle_t* paddle) {
    printf("Paddle at (%d, %d) with color %d\n", paddle->x, paddle->y, paddle->color);
}

void draw_ball(ball_t* ball) {
    printf("Ball at (%d, %d) with speed (%d, %d) and length %d with color %d\n", ball->x, ball->y, ball->speed_x, ball->speed_y, ball->length, ball->color);
}

void draw_game(game_t* game) {
    draw_ball(&game->ball);
    draw_paddle(&game->paddle1);
    draw_paddle(&game->paddle2);
}

int main(int argc, char* argv[]) {
    srand(time(NULL));
    game_t game = {
       .ball = {
           .x = 0,
           .y = 0,
           .speed_x = 0,
           .speed_y = 0,
           .length = 1,
           .color = 1,
        },
       .paddle1 = {
           .x = 0,
           .y = 0,
           .movement_x = 0,
           .movement_y = 0,
           .color = 0,
        },
       .paddle2 = {
           .x = 0,
           .y = 0,
           .movement_x = 0,
           .movement_y = 0,
           .color = 1,
        },
       .game_time = MAX_GAME_TIME,
    };

    init_ball(&game);
    init_paddles(&game);

    while (game.game_time > 0) {
        update_ball(&game);
        update_paddle1(&game);
        update_paddle2(&game);
        draw_game(&game);

        game.game_time--;
    }

    return 0;
}