//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <math.h>

#define WIDTH 79
#define HEIGHT 24
#define DELAY 100000

int main() {
    int x, y, i, j, k, l, m, n, o, p, q, r, s, t, u, v, w;
    double a, b, c, d, e, f, g, h;

    srand(time(NULL));

    while (1) {
        for (i = 0; i < HEIGHT; i++) {
            for (j = 0; j < WIDTH; j++) {
                x = j - WIDTH / 2;
                y = i - HEIGHT / 2;
                a = x * x + y * y;
                b = sqrt(a);
                c = b * b;
                d = c * c;
                e = d * d;
                f = e * e;
                g = f * f;
                h = g * g;
                k = (int)(h * 255);
                l = (int)(g * 255);
                m = (int)(f * 255);
                n = (int)(e * 255);
                o = (int)(d * 255);
                p = (int)(c * 255);
                q = (int)(b * 255);
                r = (int)(a * 255);
                s = (int)(a * 255 / 2);
                t = (int)(a * 255 / 4);
                u = (int)(a * 255 / 8);
                v = (int)(a * 255 / 16);
                w = (int)(a * 255 / 32);
                printf("\033[48;2;%d;%d;%dm  ", k, l, m);
            }
            printf("\n");
        }
        usleep(DELAY);
    }

    return 0;
}