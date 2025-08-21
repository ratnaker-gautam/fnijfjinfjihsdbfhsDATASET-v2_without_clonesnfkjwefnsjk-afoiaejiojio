//MISTRAL-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <math.h>

typedef struct {
    int x, y;
    char direction;
} vehicle;

void move(vehicle *v, char direction) {
    switch(direction) {
        case 'N':
            v->y--;
            break;
        case 'S':
            v->y++;
            break;
        case 'E':
            v->x++;
            break;
        case 'W':
            v->x--;
            break;
        default:
            printf("Invalid direction.\n");
            break;
    }
}

void print_vehicle(vehicle v) {
    printf("(%d, %d) %c\n", v.x, v.y, v.direction);
}

int main() {
    srand(time(NULL));

    vehicle my_car = {0, 0, 'E'};

    while(1) {
        printf("Current position: ");
        print_vehicle(my_car);

        int random_number = rand() % 4;
        char direction;

        switch(random_number) {
            case 0:
                direction = 'N';
                break;
            case 1:
                direction = 'S';
                break;
            case 2:
                direction = 'E';
                break;
            case 3:
                direction = 'W';
                break;
            default:
                printf("Error in random number generation.\n");
                exit(1);
        }

        move(&my_car, direction);
        usleep(500000); // Sleep for 500ms
    }

    return 0;
}