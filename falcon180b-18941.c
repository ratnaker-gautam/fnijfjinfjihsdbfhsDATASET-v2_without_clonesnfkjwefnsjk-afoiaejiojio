//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 50
#define SPEED 5

typedef struct {
    int x, y;
} Point;

void draw_map(char map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (map[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_vehicle(char map[HEIGHT][WIDTH], Point vehicle, char direction) {
    int new_x = vehicle.x;
    int new_y = vehicle.y;

    switch (direction) {
        case 'w':
            new_y--;
            break;
        case 'a':
            new_x--;
            break;
        case's':
            new_y++;
            break;
        case 'd':
            new_x++;
            break;
        default:
            break;
    }

    if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT && map[new_y][new_x] == 0) {
        vehicle.x = new_x;
        vehicle.y = new_y;
    }
}

int main() {
    srand(time(NULL));

    char map[HEIGHT][WIDTH] = { { 1, 1, 1, 1, 1, 1, 1, 1 },
                                { 1, 0, 0, 0, 0, 0, 0, 1 },
                                { 1, 0, 0, 0, 0, 0, 0, 1 },
                                { 1, 0, 0, 0, 0, 0, 0, 1 },
                                { 1, 0, 0, 0, 0, 0, 0, 1 },
                                { 1, 0, 0, 0, 0, 0, 0, 1 },
                                { 1, 1, 1, 1, 1, 1, 1, 1 } };

    Point vehicle = { 0, 0 };

    while (1) {
        system("clear");
        draw_map(map);
        printf("Vehicle position: (%d, %d)\n", vehicle.x, vehicle.y);

        char input;
        scanf("%c", &input);

        move_vehicle(map, vehicle, input);

        usleep(100000);
    }

    return 0;
}