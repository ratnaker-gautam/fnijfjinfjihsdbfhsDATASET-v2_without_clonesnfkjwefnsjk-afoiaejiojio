//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: Ken Thompson
#include <stdio.h>
#include <complex.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 100

unsigned char buffer[WIDTH * HEIGHT];

int main() {
    double cx = -0.7, cy = 0.27015, zoom = 1, movex = 0, movey = 0;
    int iter, x, y;
    double zx, zy, tmp;

    for (;;) {
        for (y = 0; y < HEIGHT; y++) {
            for (x = 0; x < WIDTH; x++) {
                zx = 1.5 * (x - WIDTH / 2) / (0.5 * zoom * WIDTH) + movex;
                zy = (y - HEIGHT / 2) / (0.5 * zoom * HEIGHT) + movey;
                iter = MAX_ITER;
                while (iter > 0 && zx * zx + zy * zy < 4) {
                    tmp = zx * zx - zy * zy + cx;
                    zy = 2.0 * zx * zy + cy;
                    zx = tmp;
                    iter--;
                }
                buffer[y * WIDTH + x] = iter == 0 ? 255 : 255 - iter * 8;
            }
        }

        FILE *fp = fopen("fractal.ppm", "wb");
        fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
        fwrite(buffer, sizeof(buffer), 1, fp);
        fclose(fp);

        printf("Fractal saved to fractal.ppm\n");

        char input[100];
        printf("Enter a command (h for help): ");
        scanf("%s", input);

        if (strcmp(input, "q") == 0) {
            break;
        } else if (strcmp(input, "h") == 0) {
            printf("Commands:\n");
            printf("  q: Quit\n");
            printf("  h: Help\n");
            printf("  z [zoom]: Zoom in or out\n");
            printf("  m [movex] [movey]: Move the fractal\n");
            printf("  c [cx] [cy]: Change the center of the fractal\n");
        } else if (strcmp(input, "z") == 0) {
            scanf("%lf", &zoom);
        } else if (strcmp(input, "m") == 0) {
            scanf("%lf %lf", &movex, &movey);
        } else if (strcmp(input, "c") == 0) {
            scanf("%lf %lf", &cx, &cy);
        }
    }

    return 0;
}