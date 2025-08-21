//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 5
#define DELAY 100000

void draw_vehicle(int x, int y) {
    printf("%c[H%c[2J", 27, 27);
    system("clear");
    printf(" %c[2J", 27);
    printf("+----+");
    for (int i = 0; i < WIDTH - 2; i++) {
        printf("--------");
    }
    printf("+");
    for (int i = 0; i < WIDTH - 2; i++) {
        printf("--------");
    }
    printf("+\n");
    printf("|");
    for (int i = 0; i < WIDTH - 2; i++) {
        printf(" ");
    }
    printf("|\n");
    printf("|");
    for (int i = 0; i < WIDTH - 2; i++) {
        printf(" ");
    }
    printf("|\n");
    printf("+");
    for (int i = 0; i < WIDTH - 2; i++) {
        printf("--------");
    }
    printf("+\n");
}

void move_vehicle(int *x, int *y, int direction) {
    switch (direction) {
        case 0:
            (*y)--;
            break;
        case 1:
            (*x)++;
            break;
        case 2:
            (*y)++;
            break;
        case 3:
            (*x)--;
            break;
    }
}

int main() {
    srand(time(NULL));
    int x = rand() % (WIDTH - 5) + 1;
    int y = rand() % (HEIGHT - 3) + 1;
    int direction = rand() % 4;

    draw_vehicle(x, y);

    while (1) {
        move_vehicle(&x, &y, direction);
        draw_vehicle(x, y);
        usleep(DELAY);
    }

    return 0;
}