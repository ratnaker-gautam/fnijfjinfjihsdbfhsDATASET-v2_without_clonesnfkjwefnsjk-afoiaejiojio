//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 10
#define MAX_SPEED 30
#define MAX_TURN 20
#define DELAY 100000

typedef struct {
    int x, y;
    int speed, turn;
} Vehicle;

void init_vehicle(Vehicle *v) {
    v->x = 0;
    v->y = 0;
    v->speed = 0;
    v->turn = 0;
}

void move_vehicle(Vehicle *v) {
    if (v->speed < MAX_SPEED) {
        v->speed += SPEED;
    }
    if (v->turn < MAX_TURN) {
        v->turn += SPEED;
    }
}

void turn_vehicle(Vehicle *v, int direction) {
    if (direction == 1) {
        v->turn = -MAX_TURN;
    } else {
        v->turn = MAX_TURN;
    }
}

void stop_vehicle(Vehicle *v) {
    v->speed = 0;
    v->turn = 0;
}

void print_vehicle(Vehicle v) {
    printf("X: %d, Y: %d, Speed: %d, Turn: %d\n", v.x, v.y, v.speed, v.turn);
}

void print_map(int map[HEIGHT][WIDTH]) {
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

int main() {
    srand(time(NULL));

    Vehicle vehicle;
    init_vehicle(&vehicle);

    int map[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j] = rand() % 2;
        }
    }

    while (1) {
        system("clear");
        print_map(map);
        print_vehicle(vehicle);

        char command;
        scanf("%c", &command);

        switch (command) {
            case 'w':
                move_vehicle(&vehicle);
                break;
            case's':
                stop_vehicle(&vehicle);
                break;
            case 'a':
                turn_vehicle(&vehicle, 1);
                break;
            case 'd':
                turn_vehicle(&vehicle, -1);
                break;
            default:
                break;
        }

        int new_x = vehicle.x + vehicle.speed;
        int new_y = vehicle.y + vehicle.turn;

        if (new_x >= WIDTH || new_y >= HEIGHT || new_x < 0 || new_y < 0) {
            printf("Game Over!\n");
            break;
        } else if (map[new_y][new_x] == 1) {
            printf("Crash!\n");
            break;
        } else {
            vehicle.x = new_x;
            vehicle.y = new_y;
        }

        usleep(DELAY);
    }

    return 0;
}