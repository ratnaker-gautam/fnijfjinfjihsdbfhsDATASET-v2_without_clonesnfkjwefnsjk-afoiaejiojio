//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

#define KEY_UP    'w'
#define KEY_DOWN  's'
#define KEY_LEFT  'a'
#define KEY_RIGHT 'd'
#define KEY_QUIT  'q'

struct car {
    int x, y;
    char direction;
};

void move_car(struct car *car, char key) {
    switch (key) {
        case KEY_UP:
            car->y--;
            break;
        case KEY_DOWN:
            car->y++;
            break;
        case KEY_LEFT:
            car->x--;
            break;
        case KEY_RIGHT:
            car->x++;
            break;
    }
}

void print_car(struct car *car) {
    printf("(%d, %d) %c\n", car->x, car->y, car->direction);
}

int main() {
    struct car car = {0, 0, 'N'};

    while (1) {
        char key = getchar();

        if (key == KEY_QUIT) {
            break;
        } else if (key == KEY_UP || key == KEY_DOWN || key == KEY_LEFT || key == KEY_RIGHT) {
            move_car(&car, key);
        }

        print_car(&car);
    }

    return 0;
}