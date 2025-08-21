//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 80
#define DROPS 500

char weather[HEIGHT][WIDTH];

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            weather[i][j] = '.';
        }
    }
}

void draw() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", weather[i][j]);
        }
        printf("\n");
    }
}

void rain() {
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        weather[y][x] = '*';
    }
}

void snow() {
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        weather[y][x] = '*';
    }
}

void storm() {
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        weather[y][x] = '*';
    }
}

int main() {
    init();
    int choice;

    do {
        system("clear");
        printf("Weather Simulation\n");
        printf("1. Rain\n");
        printf("2. Snow\n");
        printf("3. Storm\n");
        printf("4. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                rain();
                break;
            case 2:
                snow();
                break;
            case 3:
                storm();
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
        draw();
        sleep(1);
    } while (choice!= 4);

    return 0;
}