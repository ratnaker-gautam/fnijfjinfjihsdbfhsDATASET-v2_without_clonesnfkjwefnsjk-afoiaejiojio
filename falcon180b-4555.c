//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define GRAVITY 9.81 // m/s^2
#define TIME_STEP 0.01 // s
#define BOUNDARY_SIZE 10 // m
#define BALL_RADIUS 0.1 // m
#define BALL_MASS 0.1 // kg
#define BALL_VELOCITY 5 // m/s

struct Vector {
    double x;
    double y;
    double z;
};

struct Ball {
    struct Vector position;
    struct Vector velocity;
    double mass;
};

void init_ball(struct Ball *ball, double x, double y, double z, double vx, double vy, double vz) {
    ball->position.x = x;
    ball->position.y = y;
    ball->position.z = z;
    ball->velocity.x = vx;
    ball->velocity.y = vy;
    ball->velocity.z = vz;
    ball->mass = BALL_MASS;
}

void update_ball_position(struct Ball *ball, double dt) {
    ball->position.x += ball->velocity.x * dt;
    ball->position.y += ball->velocity.y * dt;
    ball->position.z += ball->velocity.z * dt;
}

void update_ball_velocity(struct Ball *ball, double dt) {
    ball->velocity.x += 0;
    ball->velocity.y += GRAVITY * dt;
    ball->velocity.z += 0;
}

int is_ball_out_of_bounds(struct Ball ball) {
    if (ball.position.x < -BOUNDARY_SIZE || ball.position.x > BOUNDARY_SIZE) {
        return 1;
    }
    if (ball.position.y < -BOUNDARY_SIZE || ball.position.y > BOUNDARY_SIZE) {
        return 1;
    }
    if (ball.position.z < -BOUNDARY_SIZE || ball.position.z > BOUNDARY_SIZE) {
        return 1;
    }
    return 0;
}

int main() {
    srand(time(NULL));

    struct Ball ball;
    init_ball(&ball, 0, 0, 0, BALL_VELOCITY, 0, 0);

    double dt = TIME_STEP;
    int steps = 0;

    while (1) {
        steps++;

        update_ball_position(&ball, dt);
        update_ball_velocity(&ball, dt);

        if (is_ball_out_of_bounds(ball)) {
            printf("Ball out of bounds after %d steps.\n", steps);
            break;
        }

        if (ball.position.y > BOUNDARY_SIZE) {
            printf("Ball hit the ground after %d steps.\n", steps);
            break;
        }
    }

    return 0;
}