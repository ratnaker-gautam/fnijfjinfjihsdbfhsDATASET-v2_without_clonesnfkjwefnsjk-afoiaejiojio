//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 50
#define PIXEL_SIZE 10

int main() {
    srand(time(NULL));

    int x = 0;
    int y = 0;
    int color = rand() % 15 + 1;
    int pixel_count = 0;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (pixel_count >= WIDTH * HEIGHT) {
                break;
            }

            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                color = rand() % 15 + 1;
            }

            printf("\033[H\033[2J");
            printf("\033[1;1H\033[2J");

            for (int k = 0; k < i; k++) {
                printf("\033[A");
            }

            for (int l = 0; l < j; l++) {
                printf("\033[C");
            }

            printf("\033[1;%d;%d;%dm\033[2J\033[1;1H\033[2J", color, color, color);
            pixel_count++;

            if (pixel_count >= WIDTH * HEIGHT) {
                break;
            }
        }

        if (pixel_count >= WIDTH * HEIGHT) {
            break;
        }
    }

    return 0;
}