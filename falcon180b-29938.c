//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 0.1

typedef struct {
    int x, y;
    char symbol;
} vehicle_t;

vehicle_t car = {.x = 0,.y = 0,.symbol = '@'};

void draw_map(void) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (i == car.y && j == car.x) {
                printf("%c", car.symbol);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_car(int direction) {
    switch (direction) {
        case 'w':
            car.y--;
            break;
        case's':
            car.y++;
            break;
        case 'a':
            car.x--;
            break;
        case 'd':
            car.x++;
            break;
        default:
            break;
    }
}

int main(void) {
    srand(time(NULL));
    int direction;

    while (1) {
        system("clear");
        draw_map();
        printf("Press w/a/s/d to move the car.\n");
        direction = toupper(getchar());
        move_car(direction);
        usleep(100000); // Delay for smoother animation
    }

    return 0;
}