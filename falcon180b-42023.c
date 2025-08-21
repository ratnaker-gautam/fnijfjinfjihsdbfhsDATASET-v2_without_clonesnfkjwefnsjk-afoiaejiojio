//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 20
#define DROPS 500

char weather[HEIGHT][WIDTH];

void init(void) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            weather[i][j] = '.';
        }
    }
}

void draw(void) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", weather[i][j]);
        }
        printf("\n");
    }
}

void drop(int x, int y) {
    if (y >= HEIGHT - 1) {
        return;
    }

    weather[y][x] = '*';

    if (x < WIDTH - 1 && weather[y][x + 1] == '.') {
        weather[y][x + 1] = '*';
    }

    if (y < HEIGHT - 2 && x < WIDTH - 1 && weather[y + 1][x + 1] == '.') {
        weather[y + 1][x + 1] = '*';
    }

    if (y < HEIGHT - 2 && x > 0 && weather[y + 1][x - 1] == '.') {
        weather[y + 1][x - 1] = '*';
    }

    if (y < HEIGHT - 2 && weather[y + 2][x] == '.') {
        weather[y + 2][x] = '*';
    }
}

void rain(void) {
    int i, j, count = 0;

    srand(time(NULL));

    for (i = 0; i < DROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        if (weather[y][x] == '.') {
            drop(x, y);
            count++;
        }
    }

    printf("Dropped %d raindrops.\n", count);
}

int main(void) {
    init();

    int choice, x, y;

    do {
        system("clear");
        draw();
        printf("Choose an option:\n");
        printf("1. Rain\n");
        printf("2. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            rain();
            break;
        case 2:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    } while (1);

    return 0;
}