//Falcon2-11B DATASET v1.0 Category: Game ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 24

int main() {
    int screen[SCREEN_HEIGHT][SCREEN_WIDTH];
    int x, y;
    int direction = 1;

    for (y = 0; y < SCREEN_HEIGHT; y++) {
        for (x = 0; x < SCREEN_WIDTH; x++) {
            screen[y][x] = 0;
        }
    }

    while (1) {
        printf("Welcome to the C Game!\n");
        printf("Choose an option:\n");
        printf("1. Move left\n");
        printf("2. Move right\n");
        printf("3. Quit\n");
        printf("Enter your choice: ");
        int choice = getchar();
        switch (choice) {
            case '1':
                if (direction == 1) {
                    direction = -1;
                } else {
                    direction = 1;
                }
                break;
            case '2':
                if (direction == -1) {
                    direction = 1;
                } else {
                    direction = -1;
                }
                break;
            case '3':
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }

        if (direction == 1) {
            screen[y][x] = 1;
        } else {
            screen[y][x] = -1;
        }

        if (x > SCREEN_WIDTH - 1 || x < 0) {
            direction = -1;
        } else if (y > SCREEN_HEIGHT - 1 || y < 0) {
            direction = -1;
        }

        if (direction == 1) {
            x++;
        } else {
            x--;
        }

        if (x < 0 || x > SCREEN_WIDTH - 1 || y < 0 || y > SCREEN_HEIGHT - 1) {
            direction = -1;
        }

        for (y = 0; y < SCREEN_HEIGHT; y++) {
            for (x = 0; x < SCREEN_WIDTH; x++) {
                printf("%d ", screen[y][x]);
            }
            printf("\n");
        }
    }

    return 0;
}