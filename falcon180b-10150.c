//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define SPEED 1

// Remote control vehicle simulation

void draw_vehicle(int x, int y, char c) {
    printf("\033[H\033[2J");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == y && j == x) {
                printf("%c", c);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_vehicle(int *x, int *y, char direction) {
    switch (direction) {
        case 'w':
            (*y)--;
            break;
        case's':
            (*y)++;
            break;
        case 'a':
            (*x)--;
            break;
        case 'd':
            (*x)++;
            break;
    }
}

int main() {
    srand(time(NULL));
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    char c = '@';

    while (1) {
        system("clear");
        draw_vehicle(x, y, c);
        char input;
        scanf("%c", &input);
        move_vehicle(&x, &y, input);
        usleep(100000);
    }

    return 0;
}