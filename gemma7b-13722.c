//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

#define PAC_MAN_SIZE 5
#define FOOD_SIZE 2

typedef struct Pacman {
    int x;
    int y;
    int direction;
} Pacman;

typedef struct Food {
    int x;
    int y;
} Food;

Pacman pac_man;
Food food;

void initialize() {
    pac_man.x = WIDTH / 2;
    pac_man.y = HEIGHT / 2;
    pac_man.direction = 0;

    food.x = rand() % WIDTH;
    food.y = rand() % HEIGHT;
}

void draw() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == pac_man.x && y == pac_man.y) {
                printf("O ");
            } else if (x == food.x && y == food.y) {
                printf("$ ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void move(int direction) {
    switch (direction) {
        case 0:
            pac_man.y--;
            break;
        case 1:
            pac_man.x++;
            break;
        case 2:
            pac_man.y++;
            break;
        case 3:
            pac_man.x--;
            break;
    }

    if (pac_man.x < 0) {
        pac_man.x = 0;
    } else if (pac_man.x >= WIDTH - PAC_MAN_SIZE) {
        pac_man.x = WIDTH - PAC_MAN_SIZE - 1;
    }

    if (pac_man.y < 0) {
        pac_man.y = 0;
    } else if (pac_man.y >= HEIGHT - PAC_MAN_SIZE) {
        pac_man.y = HEIGHT - PAC_MAN_SIZE - 1;
    }
}

int main() {
    initialize();

    draw();

    int direction = 0;

    while (1) {
        printf("Enter direction (w, a, s, d): ");
        scanf("%d", &direction);

        move(direction);

        draw();

        if (pac_man.x == food.x && pac_man.y == food.y) {
            initialize();
            draw();
        }
    }

    return 0;
}