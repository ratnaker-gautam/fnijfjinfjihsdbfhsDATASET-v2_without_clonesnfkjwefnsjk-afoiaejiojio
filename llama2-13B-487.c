//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SQUARE_SIZE 10
#define MIN_X 0
#define MAX_X (MAX_SQUARE_SIZE - 1)
#define MIN_Y 0
#define MAX_Y (MAX_SQUARE_SIZE - 1)

typedef struct {
    int x;
    int y;
} square_t;

square_t generate_random_square() {
    int x = rand() % (MAX_X - MIN_X) + MIN_X;
    int y = rand() % (MAX_Y - MIN_Y) + MIN_Y;
    return (square_t) {x, y};
}

void draw_square(square_t square) {
    printf("[%d, %d]", square.x, square.y);
}

void move_square(square_t *square, int direction) {
    switch (direction) {
        case 1: // up
            square->y--;
            break;
        case 2: // down
            square->y++;
            break;
        case 3: // left
            square->x--;
            break;
        case 4: // right
            square->x++;
            break;
    }
}

int main() {
    srand(time(NULL));

    square_t starting_square = generate_random_square();
    draw_square(starting_square);

    int direction = 1; // up

    while (1) {
        move_square(&starting_square, direction);
        draw_square(starting_square);

        switch (direction) {
            case 1: // up
                if (starting_square.y == 0) {
                    direction = 2; // down
                }
                break;
            case 2: // down
                if (starting_square.y == MAX_Y) {
                    direction = 1; // up
                }
                break;
            case 3: // left
                if (starting_square.x == 0) {
                    direction = 4; // right
                }
                break;
            case 4: // right
                if (starting_square.x == MAX_X) {
                    direction = 3; // left
                }
                break;
        }
    }

    return 0;
}