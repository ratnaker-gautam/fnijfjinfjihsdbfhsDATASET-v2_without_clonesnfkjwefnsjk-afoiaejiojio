//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_FACTOR 10000

void draw(int factor) {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < factor * WIDTH; x++) {
            printf(" ");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int factor = rand() % MAX_FACTOR + 1;
    int term1 = 0, term2 = 1, nextTerm;

    printf("Fibonacci Sequence Visualizer\n\n");

    while (1) {
        system("clear");
        draw(factor);

        int x = (WIDTH - 2) / 2;
        int y = (HEIGHT - 1) / 2;

        for (int i = 0; i < factor; i++) {
            nextTerm = term1 + term2;
            term1 = term2;
            term2 = nextTerm;

            int decimalPart = nextTerm % 1;
            int wholePart = nextTerm - decimalPart;

            int color = rand() % 7 + 30;
            printf("\033[0;31m"); // Set color to red
            printf("\033[1;1H"); // Move cursor to coordinate (1,1)

            if (decimalPart == 0) {
                printf("%d", wholePart);
            } else {
                printf("%.0f", wholePart + 0.5);
            }

            printf("\033[0m"); // Reset color

            x += WIDTH / factor;
        }

        printf("\nPress any key to generate a new sequence...");
        getchar();
    }

    return 0;
}