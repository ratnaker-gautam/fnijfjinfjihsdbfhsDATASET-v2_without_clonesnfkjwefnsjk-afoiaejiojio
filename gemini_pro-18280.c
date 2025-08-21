//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define DEG2RAD(x) (x * PI / 180.0)
#define RAD2DEG(x) (x * 180.0 / PI)

typedef struct {
    double x, y, theta;
} Pose;

typedef struct {
    double v, w;
} Twist;

Pose robot;
Twist twist;

void init() {
    robot.x = 0.0;
    robot.y = 0.0;
    robot.theta = 0.0;

    twist.v = 0.0;
    twist.w = 0.0;
}

void update(double dt) {
    robot.x += twist.v * dt * cos(robot.theta);
    robot.y += twist.v * dt * sin(robot.theta);
    robot.theta += twist.w * dt;
}

void move_forward(double distance, double speed) {
    twist.v = speed;
    twist.w = 0.0;
    while (distance > 0.0) {
        update(0.01);
        distance -= twist.v * 0.01;
    }
    twist.v = 0.0;
}

void turn(double angle, double speed) {
    twist.v = 0.0;
    twist.w = speed;
    while (fabs(angle - robot.theta) > 0.01) {
        update(0.01);
        angle -= twist.w * 0.01;
    }
    twist.w = 0.0;
}

void draw_line(double length, double angle) {
    move_forward(length, 1.0);
    turn(angle, 1.0);
}

void draw_circle(double radius, double angle) {
    double circumference = 2 * PI * radius;
    double num_steps = circumference / 0.01;
    double step_angle = angle / num_steps;
    for (int i = 0; i < num_steps; i++) {
        draw_line(0.01, step_angle);
    }
}

void draw_spiral(double radius, double angle) {
    double circumference = 2 * PI * radius;
    double num_steps = circumference / 0.01;
    double step_angle = angle / num_steps;
    double step_length = 0.01;
    for (int i = 0; i < num_steps; i++) {
        draw_line(step_length, step_angle);
        step_length += 0.01;
        step_angle += 0.01;
    }
}

void draw_star(double radius, double num_points) {
    double angle = 2 * PI / num_points;
    for (int i = 0; i < num_points; i++) {
        draw_line(radius, angle * i);
        draw_line(radius * 0.5, angle * i + angle / 2);
    }
}

void draw_maze(int width, int height) {
    int maze[width][height];
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            if (i == 0 || i == width - 1 || j == 0 || j == height - 1) {
                maze[i][j] = 1; // Wall
            } else {
                maze[i][j] = 0; // Empty space
            }
        }
    }
    // Generate random maze
    srand(time(NULL));
    for (int i = 1; i < width - 1; i++) {
        for (int j = 1; j < height - 1; j++) {
            if (rand() % 2 == 0) {
                maze[i][j] = 1; // Wall
            }
        }
    }
    // Draw maze
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            if (maze[i][j] == 0) {
                draw_line(0.01, 0.0);
            } else {
                draw_line(0.01, PI / 2);
            }
        }
    }
}

void main() {
    init();

    // Draw a line
    draw_line(10.0, PI / 2);

    // Draw a circle
    draw_circle(5.0, 2 * PI);

    // Draw a spiral
    draw_spiral(5.0, 2 * PI);

    // Draw a star
    draw_star(5.0, 5);

    // Draw a maze
    draw_maze(10, 10);
}