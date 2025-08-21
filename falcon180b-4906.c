//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 5
#define DELAY 100000

enum direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

void draw_vehicle(int x, int y) {
    printf("%c", '@');
}

void move_vehicle(int *x, int *y, enum direction dir) {
    switch (dir) {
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

int main() {
    srand(time(NULL));

    int vehicle_x = rand() % WIDTH;
    int vehicle_y = rand() % HEIGHT;

    enum direction vehicle_dir = LEFT;

    while (1) {
        system("clear");
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (i == vehicle_y && j == vehicle_x) {
                    draw_vehicle(j, i);
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        int key = getchar();

        switch (key) {
            case 'w':
                move_vehicle(&vehicle_x, &vehicle_y, UP);
                break;
            case's':
                move_vehicle(&vehicle_x, &vehicle_y, DOWN);
                break;
            case 'a':
                move_vehicle(&vehicle_x, &vehicle_y, LEFT);
                break;
            case 'd':
                move_vehicle(&vehicle_x, &vehicle_y, RIGHT);
                break;
            default:
                break;
        }

        usleep(DELAY);
    }

    return 0;
}