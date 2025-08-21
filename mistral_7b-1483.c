//MISTRAL-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20
#define VEHICLE_SIZE 3
#define LEFT 0
#define RIGHT 1
#define FORWARD 2
#define BACKWARD 3

typedef struct {
    int x;
    int y;
    int direction;
} vehicle_t;

typedef struct {
    int button_left;
    int button_right;
    int button_forward;
    int button_backward;
} remote_t;

void print_map(int map[WIDTH][HEIGHT]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", map[j][i] == 0 ? '.' : '#');
        }
        printf("\n");
    }
}

void move_vehicle(vehicle_t* vehicle, int map[WIDTH][HEIGHT], remote_t remote) {
    int next_x = vehicle->x;
    int next_y = vehicle->y;

    switch (vehicle->direction) {
        case LEFT:
            next_x--;
            break;
        case RIGHT:
            next_x++;
            break;
        case FORWARD:
            next_y++;
            if (map[next_x][next_y] == '#') {
                printf("Vehicle hit obstacle, cannot move forward.\n");
                return;
            }
            break;
        case BACKWARD:
            next_y--;
            if (map[next_x][next_y] == '#') {
                printf("Vehicle hit obstacle, cannot move backward.\n");
                return;
            }
            break;
    }

    if (map[next_x][next_y] == '.') {
        vehicle->x = next_x;
        vehicle->y = next_y;

        map[vehicle->x][vehicle->y] = 'V';
    } else {
        printf("Vehicle cannot move in that direction.\n");
    }
}

int main() {
    srand(time(NULL));

    int map[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            map[i][j] = rand() % 2;
        }
    }

    vehicle_t vehicle = {.x = WIDTH / 2, .y = HEIGHT / 2, .direction = FORWARD};
    remote_t remote = {.button_left = 0, .button_right = 0, .button_forward = 0, .button_backward = 0};

    while (true) {
        print_map(map);

        remote.button_left = rand() % 2;
        remote.button_right = rand() % 2;
        remote.button_forward = rand() % 2;
        remote.button_backward = rand() % 2;

        move_vehicle(&vehicle, map, remote);

        usleep(100000); // Simulate delay between remote control button presses
    }

    return 0;
}