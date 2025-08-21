//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define BLACK "\033[0;30m"
#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define YELLOW "\033[0;33m"
#define BLUE "\033[0;34m"
#define MAGENTA "\033[0;35m"
#define CYAN "\033[0;36m"
#define WHITE "\033[0;37m"
#define RESET "\033[0m"

int main() {
    srand(time(NULL));
    int screen[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = rand() % 7;
        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            switch (screen[i][j]) {
                case 0:
                    printf(BLACK);
                    break;
                case 1:
                    printf(RED);
                    break;
                case 2:
                    printf(GREEN);
                    break;
                case 3:
                    printf(YELLOW);
                    break;
                case 4:
                    printf(BLUE);
                    break;
                case 5:
                    printf(MAGENTA);
                    break;
                case 6:
                    printf(CYAN);
                    break;
            }
            printf("  ");
        }
        printf("\n");
    }

    return 0;
}