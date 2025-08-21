//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define SPEED 2
#define TURN_SPEED 1
#define DELAY 10000

void draw_vehicle(int x, int y, char dir) {
    if (dir == 'N') {
        printf(" %c ", 219);
    } else if (dir == 'S') {
        printf(" %c ", 217);
    } else if (dir == 'E') {
        printf(" %c ", 218);
    } else if (dir == 'W') {
        printf(" %c ", 216);
    }
}

void draw_road(int x, int y) {
    if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
        printf("+");
    } else {
        printf("-");
    }
}

int main() {
    srand(time(NULL));
    int road[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            road[i][j] = rand() % 2;
        }
    }

    int vehicle_x = rand() % WIDTH;
    int vehicle_y = rand() % HEIGHT;
    char vehicle_dir = 'N';

    while (1) {
        system("clear");
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (road[i][j]) {
                    printf(" ");
                } else {
                    draw_road(j, i);
                }
            }
            printf("\n");
        }

        draw_vehicle(vehicle_x, vehicle_y, vehicle_dir);

        if (vehicle_dir == 'N' && vehicle_y > 0 && road[vehicle_y - 1][vehicle_x] == 0) {
            vehicle_y--;
        } else if (vehicle_dir == 'S' && vehicle_y < HEIGHT - 1 && road[vehicle_y + 1][vehicle_x] == 0) {
            vehicle_y++;
        } else if (vehicle_dir == 'E' && vehicle_x < WIDTH - 1 && road[vehicle_y][vehicle_x + 1] == 0) {
            vehicle_x++;
        } else if (vehicle_dir == 'W' && vehicle_x > 0 && road[vehicle_y][vehicle_x - 1] == 0) {
            vehicle_x--;
        }

        usleep(DELAY);
    }

    return 0;
}