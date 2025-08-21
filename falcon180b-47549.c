//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define PIXEL_SIZE 10

int main() {
    srand(time(NULL));
    int screen[HEIGHT][WIDTH];
    int color = 0;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = rand() % 2;
            if (screen[i][j] == 1) {
                color = rand() % 7;
            }
        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (screen[i][j] == 1) {
                int x = i * PIXEL_SIZE;
                int y = j * PIXEL_SIZE;
                switch (color) {
                    case 0:
                        printf("\033[38;5;196m");
                        break;
                    case 1:
                        printf("\033[38;5;208m");
                        break;
                    case 2:
                        printf("\033[38;5;226m");
                        break;
                    case 3:
                        printf("\033[38;5;245m");
                        break;
                    case 4:
                        printf("\033[38;5;253m");
                        break;
                    case 5:
                        printf("\033[38;5;232m");
                        break;
                    case 6:
                        printf("\033[38;5;233m");
                        break;
                }
                printf("\033[48;2;0;0;0m ");
                printf("\033[0m");
            } else {
                printf("\033[48;2;0;0;0m ");
                printf("\033[0m");
            }
        }
        printf("\n");
    }

    return 0;
}