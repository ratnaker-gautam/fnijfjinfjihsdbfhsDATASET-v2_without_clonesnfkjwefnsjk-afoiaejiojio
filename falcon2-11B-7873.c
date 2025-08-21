//Falcon2-11B DATASET v1.0 Category: Physics simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x;
    double y;
    double dx;
    double dy;
    int direction;
} point;

int main() {
    double wall_x = 0.0;
    double wall_y = 0.0;
    double ball_x = 0.0;
    double ball_y = 0.0;
    double ball_dx = 0.0;
    double ball_dy = 0.0;
    int direction = 0;
    int i;

    point wall = {wall_x, wall_y, 0.0, 0.0, 1};
    point ball = {ball_x, ball_y, ball_dx, ball_dy, direction};

    printf("Simulating ball bouncing off wall\n");

    for (i = 0; i < 1000; i++) {
        wall_x += wall.dx;
        wall_y += wall.dy;
        ball_x += ball.dx;
        ball_y += ball.dy;

        // Update the direction if the ball hits the wall
        if (wall.x <= ball.x && wall.y <= ball.y && fabs(wall.x - ball.x) < 0.0001 && fabs(wall.y - ball.y) < 0.0001) {
            if (wall.direction == 0) {
                ball.direction = 1;
                ball.dx *= -1;
                ball.dy *= -1;
            } else {
                ball.direction = 0;
                ball.dx *= -1;
                ball.dy *= -1;
            }
        }

        // Print the current state of the ball and wall
        printf("x = %.2f, y = %.2f, dx = %.2f, dy = %.2f, direction = %d\n", ball.x, ball.y, ball.dx, ball.dy, ball.direction);
    }

    return 0;
}