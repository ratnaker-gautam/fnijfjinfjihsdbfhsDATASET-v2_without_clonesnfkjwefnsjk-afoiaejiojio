//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
    int speed;
    int direction;
} Vehicle;

void draw_vehicle(Vehicle* v, int color) {
    int i = v->x - 2;
    int j = v->y - 1;

    printf("\033[H\033[2J"); // clear screen

    for (int k = 0; k < 20; k++) {
        for (int l = 0; l < 40; l++) {
            if ((i == l && j == k) || (i + 2 == l && j == k)) {
                printf("\033[48;5;%dm \033[0m", color);
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void move_vehicle(Vehicle* v) {
    v->x += v->speed * v->direction;

    if (v->x < 0) {
        v->x = 0;
    } else if (v->x >= 20) {
        v->x = 20 - 2;
    }

    if (v->y < 0) {
        v->y = 0;
    } else if (v->y >= 40) {
        v->y = 40 - 2;
    }
}

int main() {
    srand(time(NULL));

    Vehicle vehicle = {0, 0, 1, 1};
    int color = rand() % 8 + 30;

    while (1) {
        draw_vehicle(&vehicle, color);
        move_vehicle(&vehicle);

        if (vehicle.x == 20 - 2 && vehicle.y == 40 - 2) {
            printf("\nCongratulations! You have reached the end.\n");
            break;
        }

        usleep(100000);
    }

    return 0;
}