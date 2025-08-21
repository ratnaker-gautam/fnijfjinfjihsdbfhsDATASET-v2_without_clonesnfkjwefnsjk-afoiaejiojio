//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH  800
#define HEIGHT 600

int main() {
    int x, y;
    double cx, cy;
    double zx, zy;
    double oldzx, oldzy;
    int iteration;
    int max_iteration = 500;
    double zoom = 1.0;
    double moveX = -0.5;
    double moveY = 0.0;

    FILE *fp = fopen("fractal.ppm", "wb");
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            cx = (x - WIDTH / 2.0) / (0.5 * zoom * WIDTH) + moveX;
            cy = (y - HEIGHT / 2.0) / (0.5 * zoom * HEIGHT) + moveY;
            zx = 0.0;
            zy = 0.0;
            iteration = max_iteration;

            while (zx * zx + zy * zy < 4.0 && iteration > 0) {
                oldzx = zx;
                oldzy = zy;
                zx = oldzx * oldzx - oldzy * oldzy + cx;
                zy = 2.0 * oldzx * oldzy + cy;
                iteration--;
            }

            if (iteration == 0) {
                fprintf(fp, "%c%c%c", 0, 0, 0);
            } else {
                double color = iteration / (double) max_iteration;
                int red = (int) (9 * (1 - color) * color * color * color * 255);
                int green = (int) (15 * (1 - color) * (1 - color) * color * color * 255);
                int blue = (int) (8.5 * (1 - color) * (1 - color) * (1 - color) * color * 255);
                fprintf(fp, "%c%c%c", red, green, blue);
            }
        }
    }

    fclose(fp);

    return 0;
}