//MISTRAL-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 25
#define HEIGHT 25
#define VEHICLE_SIZE 3

typedef struct {
    int x;
    int y;
    char direction;
} vehicle_t;

void move_vehicle(vehicle_t *vehicle, char direction) {
    switch (direction) {
        case 'N':
            vehicle->y--;
            break;
        case 'S':
            vehicle->y++;
            break;
        case 'E':
            vehicle->x++;
            break;
        case 'W':
            vehicle->x--;
            break;
        default:
            printf("Invalid direction.\n");
            break;
    }
}

void print_grid(vehicle_t vehicle) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (i == vehicle.y && j == vehicle.x)
                printf(" R ");
            else
                printf(i % 2 == 0 ? "%2d " : "%c ", j);
        }
        printf("\n");
    }
}

int main() {
    vehicle_t vehicle = { .x = WIDTH / 2, .y = HEIGHT / 2, .direction = 'E' };
    int command;

    srand(time(NULL));

    printf("Remote Control Vehicle Simulation\n");
    print_grid(vehicle);

    while (1) {
        printf("\nEnter command (N, S, E, W, Q): ");
        scanf("%d", &command);

        switch (command) {
            case 58: // ':' for quit
                goto exit;
            case 'N':
                move_vehicle(&vehicle, 'N');
                break;
            case 'S':
                move_vehicle(&vehicle, 'S');
                break;
            case 'E':
                move_vehicle(&vehicle, 'E');
                break;
            case 'W':
                move_vehicle(&vehicle, 'W');
                break;
            default:
                printf("Invalid command.\n");
                break;
        }

        print_grid(vehicle);
    }

exit:
    printf("Program terminated.\n");
    return 0;
}