//Falcon2-11B DATASET v1.0 Category: Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 60
#define COLOR_WHITE '\033[0;37m'
#define COLOR_BLACK '\033[0;30m'

int main(int argc, char *argv[]) {
    srand(time(NULL));

    char field[HEIGHT][WIDTH];
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            field[i][j] = '-';
        }
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            field[i][j] = '.';
        }
    }

    printf("Welcome to the Snake Game!\n");

    printf("%s", COLOR_WHITE);
    printf("%s\n", COLOR_BLACK);

    printf("%s\n", COLOR_BLACK);
    for (i = 0; i < HEIGHT; i++) {
        printf("%s", field[i]);
    }
    printf("%s\n", COLOR_BLACK);

    printf("%s\n", COLOR_BLACK);

    while (1) {
        printf("%s\n", COLOR_BLACK);
        for (i = 0; i < HEIGHT; i++) {
            printf("%s", field[i]);
        }
        printf("%s\n", COLOR_BLACK);

        int snake_x = rand() % WIDTH;
        int snake_y = rand() % HEIGHT;

        field[snake_y][snake_x] = 'S';

        if (snake_x == 0 || snake_x == WIDTH - 1 || snake_y == 0 || snake_y == HEIGHT - 1) {
            printf("%s\n", COLOR_WHITE);
            printf("Snake is out of bounds, game over!\n");
            printf("%s\n", COLOR_BLACK);
            break;
        }

        for (i = 0; i < HEIGHT; i++) {
            for (j = 0; j < WIDTH; j++) {
                if (field[i][j] == 'S') {
                    field[i][j] = '.';
                }
            }
        }

        int direction = 0;
        int food_x = rand() % WIDTH;
        int food_y = rand() % HEIGHT;

        while (1) {
            printf("%s\n", COLOR_BLACK);
            for (i = 0; i < HEIGHT; i++) {
                printf("%s", field[i]);
            }
            printf("%s\n", COLOR_BLACK);

            printf("%s\n", COLOR_BLACK);
            printf("Enter the direction (N, E, S, W): ");
            scanf("%d", &direction);

            switch (direction) {
                case 0:
                    snake_x -= 1;
                    break;
                case 1:
                    snake_x += 1;
                    break;
                case 2:
                    snake_y -= 1;
                    break;
                case 3:
                    snake_y += 1;
                    break;
            }

            if (snake_x == food_x && snake_y == food_y) {
                printf("%s\n", COLOR_WHITE);
                printf("You found the food, snake is getting longer!\n");
                printf("%s\n", COLOR_BLACK);

                field[snake_y][snake_x] = 'S';
                field[snake_y][snake_x - 1] = 'S';
                field[snake_y][snake_x + 1] = 'S';
                field[snake_y - 1][snake_x] = 'S';
                field[snake_y + 1][snake_x] = 'S';

                snake_x = rand() % WIDTH;
                snake_y = rand() % HEIGHT;

                if (snake_x == 0 || snake_x == WIDTH - 1 || snake_y == 0 || snake_y == HEIGHT - 1) {
                    printf("%s\n", COLOR_WHITE);
                    printf("Snake is out of bounds, game over!\n");
                    printf("%s\n", COLOR_BLACK);
                    break;
                }

                for (i = 0; i < HEIGHT; i++) {
                    for (j = 0; j < WIDTH; j++) {
                        if (field[i][j] == 'S') {
                            field[i][j] = '.';
                        }
                    }
                }
            }

            printf("%s\n", COLOR_BLACK);
            for (i = 0; i < HEIGHT; i++) {
                printf("%s", field[i]);
            }
            printf("%s\n", COLOR_BLACK);

            if (snake_x == food_x && snake_y == food_y) {
                break;
            }
        }
    }

    printf("%s\n", COLOR_BLACK);
    printf("Game over, press any key to exit...");
    getchar();
    return 0;
}