//Falcon2-11B DATASET v1.0 Category: Fractal Generation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void* generate_fractal(void* args);
void* colorize_fractal(void* args);

int main() {
    pthread_t thread1, thread2;
    pthread_create(&thread1, NULL, generate_fractal, NULL);
    pthread_create(&thread2, NULL, colorize_fractal, NULL);
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    return 0;
}

void* generate_fractal(void* args) {
    // Generate the fractal
    int x = 0;
    int y = 0;
    int z = 0;
    while (1) {
        // Generate fractal point
        if (x < 0 || x > 1 || y < 0 || y > 1 || z < 0 || z > 1)
            continue;
        printf("(%d,%d,%d)\n", x, y, z);
        z += 1;
        if (z >= 255) {
            z = 0;
            x += 1;
            if (x >= 255) {
                x = 0;
                y += 1;
                if (y >= 255) {
                    y = 0;
                    break;
                }
            }
        }
    }
    pthread_exit(NULL);
}

void* colorize_fractal(void* args) {
    // Colorize the fractal
    int r = 0;
    int g = 0;
    int b = 0;
    while (1) {
        // Colorize fractal point
        if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
            continue;
        printf("(%d,%d,%d)\n", r, g, b);
        r += 1;
        if (r >= 255) {
            r = 0;
            g += 1;
            if (g >= 255) {
                g = 0;
                b += 1;
                if (b >= 255) {
                    b = 0;
                    break;
                }
            }
        }
    }
    pthread_exit(NULL);
}