//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: funny
#include <stdio.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600

int main() {
    double complex c = -0.7 + 0.27015i;
    double complex z;
    int iterations;
    char buffer[WIDTH][HEIGHT];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            z = 0;
            iterations = 0;
            while (cabs(z) < 2 && iterations < 255) {
                z = z*z + c;
                iterations++;
            }
            buffer[x][y] = iterations;
        }
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            switch (buffer[x][y]) {
                case 1:
                    printf(" ");
                    break;
                case 2:
                    printf(".");
                    break;
                case 4:
                    printf("~");
                    break;
                case 8:
                    printf("=");
                    break;
                case 16:
                    printf("*");
                    break;
                case 32:
                    printf("o");
                    break;
                case 64:
                    printf("@");
                    break;
                case 128:
                    printf("#");
                    break;
                default:
                    printf("%d", buffer[x][y]);
                    break;
            }
        }
        printf("\n");
    }

    return 0;
}