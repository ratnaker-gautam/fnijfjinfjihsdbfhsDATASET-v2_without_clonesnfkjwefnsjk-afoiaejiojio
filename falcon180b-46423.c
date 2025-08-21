//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define SPEED 10
#define MAX_SPEED 50
#define DELAY 100
#define ACCELERATION 5

enum {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

void draw_car(int x, int y, int speed) {
    int car_width = (int) ((double) speed / MAX_SPEED * (double) WIDTH);
    int car_height = HEIGHT;

    if (speed > MAX_SPEED) {
        car_height += 2;
    }

    for (int i = 0; i < car_height; i++) {
        for (int j = 0; j < car_width; j++) {
            printf("*");
        }
        printf("\n");
    }
}

void move_car(int *x, int *y, int direction) {
    switch (direction) {
        case UP:
            (*y)--;
            break;
        case DOWN:
            (*y)++;
            break;
        case LEFT:
            (*x)--;
            break;
        case RIGHT:
            (*x)++;
            break;
    }
}

void accelerate_car(int *speed) {
    if (*speed < MAX_SPEED) {
        (*speed) += ACCELERATION;
    }
}

void decelerate_car(int *speed) {
    if (*speed > 0) {
        (*speed) -= ACCELERATION;
    }
}

int main() {
    srand(time(NULL));
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    int speed = rand() % MAX_SPEED;

    while (1) {
        system("clear");
        draw_car(x, y, speed);
        printf("Speed: %d\n", speed);

        int input;
        scanf("%d", &input);

        switch (input) {
            case UP:
                move_car(&x, &y, UP);
                break;
            case DOWN:
                move_car(&x, &y, DOWN);
                break;
            case LEFT:
                move_car(&x, &y, LEFT);
                break;
            case RIGHT:
                move_car(&x, &y, RIGHT);
                break;
            case 'a':
                accelerate_car(&speed);
                break;
            case 'd':
                decelerate_car(&speed);
                break;
            default:
                printf("Invalid input\n");
        }

        usleep(DELAY * 1000);
    }

    return 0;
}