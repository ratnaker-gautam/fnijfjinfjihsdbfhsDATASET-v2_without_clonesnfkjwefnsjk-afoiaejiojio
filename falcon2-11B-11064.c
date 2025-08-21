//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20
#define DIRECTIONS 4

typedef enum {
    LEFT, RIGHT, UP, DOWN
} Directions;

typedef struct {
    int x;
    int y;
    int speed;
    Directions direction;
} Pacman;

typedef struct {
    int x;
    int y;
    int food;
} Food;

void print_pacman(Pacman *pacman) {
    printf("X: %d, Y: %d, Speed: %d, Direction: %s\n", pacman->x, pacman->y, pacman->speed, pacman->direction == LEFT? "LEFT" : pacman->direction == RIGHT? "RIGHT" : pacman->direction == UP? "UP" : "DOWN");
}

void print_food(Food *food) {
    printf("X: %d, Y: %d, Food: %d\n", food->x, food->y, food->food);
}

int main() {
    Pacman pacman = {0, 0, 3, LEFT};
    Food food = {10, 10, 1};

    while (1) {
        printf("Current Pacman Position: ");
        print_pacman(&pacman);
        printf("Current Food Position: ");
        print_food(&food);

        if (pacman.x == food.x && pacman.y == food.y) {
            printf("Pacman has eaten the food!\n");
            food.food = 0;
        }

        if (pacman.direction == LEFT) {
            pacman.x -= pacman.speed;
        } else if (pacman.direction == RIGHT) {
            pacman.x += pacman.speed;
        } else if (pacman.direction == UP) {
            pacman.y -= pacman.speed;
        } else if (pacman.direction == DOWN) {
            pacman.y += pacman.speed;
        }
    }

    return 0;
}