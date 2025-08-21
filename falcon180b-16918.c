//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 5
#define DELAY 100000

void draw_vehicle(int x, int y) {
    printf("%c[H%c[2J", 27, 27);
    printf("+----+");
    for (int i = 0; i < WIDTH - 2; i++) {
        printf("---+");
    }
    printf("----+\n");
    printf("|");
    for (int i = 0; i < WIDTH - 2; i++) {
        printf(" ");
    }
    printf("|\n");
    printf("+");
    for (int i = 0; i < WIDTH - 2; i++) {
        printf("-");
    }
    printf("-+\n");
    printf("|");
    for (int i = 0; i < WIDTH - 2; i++) {
        printf(" ");
    }
    printf("|\n");
    printf("+----+\n");
    int vehicle_x = x * (WIDTH - 2) / (HEIGHT - 1);
    int vehicle_y = y * (HEIGHT - 1) / (HEIGHT - 1);
    printf("%c[%d;%dH%c[0m", 27, vehicle_x, vehicle_y, 27);
}

int main() {
    srand(time(NULL));
    int vehicle_x = rand() % (WIDTH - 2) + 1;
    int vehicle_y = rand() % (HEIGHT - 1) + 1;
    int direction = rand() % 4;
    int speed = SPEED;
    int delay = DELAY;

    while (1) {
        system("clear");
        draw_vehicle(vehicle_x, vehicle_y);
        printf("Speed: %d Delay: %d\n", speed, delay);
        switch (direction) {
            case 0:
                vehicle_y--;
                break;
            case 1:
                vehicle_x++;
                break;
            case 2:
                vehicle_y++;
                break;
            case 3:
                vehicle_x--;
                break;
        }
        if (vehicle_x < 1 || vehicle_x >= WIDTH - 2 || vehicle_y < 1 || vehicle_y >= HEIGHT - 1) {
            direction = rand() % 4;
            speed = SPEED;
            delay = DELAY;
        } else if (speed > 1) {
            speed--;
            delay += 1000;
        } else if (speed < SPEED) {
            speed++;
            delay -= 1000;
        }
        usleep(delay * 1000);
    }

    return 0;
}