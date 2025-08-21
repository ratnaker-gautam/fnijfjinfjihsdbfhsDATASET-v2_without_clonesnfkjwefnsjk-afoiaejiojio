//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Dennis Ritchie
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<math.h>

#define RANGE 8
#define MAX_SPEED 3
#define MIN_SPEED 1

#define UP 1
#define DOWN 2
#define LEFT 3
#define RIGHT 4

typedef struct {
    int x;
    int y;
} Point;

int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

Point rand_point() {
    Point p;
    p.x = rand_int(0, RANGE);
    p.y = rand_int(0, RANGE);
    return p;
}

void print_point(Point p) {
    printf("(%d, %d)\n", p.x, p.y);
}

int main() {
    srand(time(NULL));

    Point robot = rand_point();
    Point target = rand_point();

    while (robot.x!= target.x || robot.y!= target.y) {
        int dir = rand_int(0, 3);
        switch (dir) {
            case UP:
                if (robot.y > 0) {
                    robot.y--;
                }
                break;
            case DOWN:
                if (robot.y < RANGE - 1) {
                    robot.y++;
                }
                break;
            case LEFT:
                if (robot.x > 0) {
                    robot.x--;
                }
                break;
            case RIGHT:
                if (robot.x < RANGE - 1) {
                    robot.x++;
                }
                break;
        }
        printf("Robot moved to ");
        print_point(robot);
    }

    printf("Robot reached target at ");
    print_point(target);

    return 0;
}