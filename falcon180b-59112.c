//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define BORDER 2
#define CAR_SIZE 3
#define SPEED 2
#define DELAY 10

void draw_field(char field[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            if (field[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_car(char field[HEIGHT][WIDTH], int *x, int *y) {
    if (field[*y][*x + CAR_SIZE - 1] == 1) {
        field[*y][*x + CAR_SIZE - 1] = 0;
        field[*y][*x] = 1;
        (*x)++;
    } else if (field[*y][*x - CAR_SIZE + 1] == 1) {
        field[*y][*x - CAR_SIZE + 1] = 0;
        field[*y][*x] = 1;
        (*x)--;
    } else if (field[*y - 1][*x + CAR_SIZE - 1] == 1) {
        field[*y - 1][*x + CAR_SIZE - 1] = 0;
        field[*y - 1][*x] = 1;
        (*y)--;
    } else if (field[*y + 1][*x - CAR_SIZE + 1] == 1) {
        field[*y + 1][*x - CAR_SIZE + 1] = 0;
        field[*y + 1][*x] = 1;
        (*y)++;
    }
}

int main() {
    srand(time(NULL));
    char field[HEIGHT][WIDTH];
    int car_x = (rand() % (WIDTH - CAR_SIZE)) + BORDER;
    int car_y = (rand() % (HEIGHT - CAR_SIZE)) + BORDER;
    field[car_y][car_x] = 1;
    int x = car_x, y = car_y;

    while (1) {
        system("clear");
        draw_field(field);
        move_car(field, &x, &y);
        usleep(DELAY * 1000);
    }

    return 0;
}