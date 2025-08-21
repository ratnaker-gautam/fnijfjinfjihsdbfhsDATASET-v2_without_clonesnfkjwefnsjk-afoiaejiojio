//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point center;
    double radius;
} Circle;

void draw_circle(Circle c) {
    Point p;
    for (double theta = 0; theta < 2 * PI; theta += 0.1) {
        p.x = c.center.x + c.radius * cos(theta);
        p.y = c.center.y + c.radius * sin(theta);
        printf("%.2f %.2f\n", p.x, p.y);
    }
}

int main() {
    // Initialize the robot's position and heading
    Point robot_pos = {0, 0};
    double robot_heading = 0;

    // Initialize the environment
    Circle obstacle1 = {{10, 10}, 5};
    Circle obstacle2 = {{20, 20}, 5};

    // Define the robot's movement functions
    void move_forward(double distance) {
        robot_pos.x += cos(robot_heading) * distance;
        robot_pos.y += sin(robot_heading) * distance;
    }

    void turn_left(double angle) {
        robot_heading -= angle;
    }

    void turn_right(double angle) {
        robot_heading += angle;
    }

    // Plan the robot's path
    move_forward(10);
    turn_left(PI / 2);
    move_forward(20);
    turn_right(PI / 2);
    move_forward(10);

    // Draw the robot's path and obstacles
    draw_circle(obstacle1);
    draw_circle(obstacle2);

    printf("Robot path:\n");
    for (double theta = 0; theta < 2 * PI; theta += 0.1) {
        Point p;
        p.x = robot_pos.x + 5 * cos(theta);
        p.y = robot_pos.y + 5 * sin(theta);
        printf("%.2f %.2f\n", p.x, p.y);
    }

    return 0;
}