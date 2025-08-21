//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define BALL_RADIUS 2
#define GRAVITY 0.98
#define FPS 60
#define DELTA_TIME 1.0 / FPS

typedef struct {
    int x, y;
} Vector2;

typedef struct {
    Vector2 position, velocity, acceleration;
    float mass;
} Body;

Body ball;

void update_physics() {
    Vector2 force = {0, 0};
    Vector2 old_position = ball.position;

    ball.acceleration.x = 0;
    ball.acceleration.y = GRAVITY;

    force.x += sin(ball.position.x / 10.0) * 10;
    force.y += cos(ball.position.y / 15.0) * 20;

    ball.acceleration.x += force.x / ball.mass;
    ball.acceleration.y += force.y / ball.mass;

    ball.velocity.x += ball.acceleration.x * DELTA_TIME;
    ball.velocity.y += ball.acceleration.y * DELTA_TIME;

    ball.position.x += ball.velocity.x * DELTA_TIME;
    ball.position.y += ball.velocity.y * DELTA_TIME;

    if (ball.position.y > HEIGHT - BALL_RADIUS) {
        ball.position.y = HEIGHT - BALL_RADIUS;
        ball.velocity.y = -sqrt(2 * GRAVITY * (BALL_RADIUS + HEIGHT - ball.position.y));
    }
}

int main() {
    srand(time(NULL));
    ball.position.x = rand() % WIDTH + WIDTH / 2;
    ball.position.y = rand() % (HEIGHT - 2 * BALL_RADIUS) + BALL_RADIUS;
    ball.mass = 1;

    int frame_count = 0;

    while (1) {
        update_physics();

        printf("\033[H\033[2J"); // Clear terminal
        printf("\033[%d;%dH", ball.position.y + BALL_RADIUS, ball.position.x);
        putchar('O');

        frame_count++;
        if (frame_count % FPS == 0) {
            printf("\033[%d;1HFPS: %d", 1, frame_count / FPS);
        }

        usleep(DELTA_TIME * 1000000);
    }

    return 0;
}