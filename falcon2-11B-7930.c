//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

int main() {
    int grid[MAX_SIZE][MAX_SIZE];
    int i, j, k, num;

    srand(time(NULL));

    // Initialize grid
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            grid[i][j] = rand() % 2? 1 : 0;
        }
    }

    printf("Your ship is floating in space.\n");
    printf("There are %d asteroids in front of you.\n", MAX_SIZE * MAX_SIZE);

    while (1) {
        printf("You have %d fuel units left.\n", num);
        printf("What do you want to do?\n");
        printf("1. Move forward\n");
        printf("2. Turn left\n");
        printf("3. Turn right\n");
        printf("4. Fire lasers\n");
        printf("5. View status\n");
        printf("6. Exit\n");
        scanf("%d", &num);

        switch (num) {
            case 1:
                i = grid[i % MAX_SIZE][MAX_SIZE - 1];
                j = MAX_SIZE - 1;
                break;
            case 2:
                i = grid[MAX_SIZE - 1][j % MAX_SIZE];
                j = j % MAX_SIZE;
                break;
            case 3:
                i = grid[j % MAX_SIZE][MAX_SIZE - 1];
                j = MAX_SIZE - 1;
                break;
            case 4:
                for (k = 0; k < MAX_SIZE; k++) {
                    grid[i][k] = 1;
                    grid[k][j] = 1;
                }
                break;
            case 5:
                printf("Fuel: %d\n", num);
                printf("Asteroids remaining: %d\n", MAX_SIZE * MAX_SIZE - 1);
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid input\n");
        }
    }
}