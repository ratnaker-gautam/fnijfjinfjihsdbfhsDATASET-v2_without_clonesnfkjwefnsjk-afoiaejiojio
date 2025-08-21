//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20
#define NUM_STARS 100

typedef struct {
    int x;
    int y;
} Point;

Point stars[NUM_STARS];

void init() {
    srand(time(NULL));
    for (int i = 0; i < NUM_STARS; i++) {
        stars[i].x = rand() % WIDTH;
        stars[i].y = rand() % HEIGHT;
    }
}

void draw() {
    for (int i = 0; i < NUM_STARS; i++) {
        printf("*");
    }
    printf("\n");
}

int main() {
    init();
    int playerX = 0;
    int playerY = 0;

    while (1) {
        system("clear");
        draw();

        char input;
        scanf("%c", &input);

        switch (input) {
            case 'w':
                playerY--;
                break;
            case's':
                playerY++;
                break;
            case 'a':
                playerX--;
                break;
            case 'd':
                playerX++;
                break;
            default:
                break;
        }

        int hit = 0;
        for (int i = 0; i < NUM_STARS; i++) {
            if (stars[i].x == playerX && stars[i].y == playerY) {
                printf("You hit a star!\n");
                hit = 1;
                break;
            }
        }

        if (!hit) {
            printf("You missed all the stars.\n");
        }

        if (playerX < 0 || playerX >= WIDTH || playerY < 0 || playerY >= HEIGHT) {
            printf("You fell off the edge of space!\n");
            return 0;
        }
    }

    return 0;
}