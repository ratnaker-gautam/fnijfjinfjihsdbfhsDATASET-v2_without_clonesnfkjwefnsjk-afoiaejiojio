//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

// Function to generate fractal image
void generate_fractal(int x, int y, int iterations) {
    double real = x / WIDTH * 3.0 - 2.0;
    double imag = y / HEIGHT * 2.0 - 1.0;

    int i;
    for (i = 0; i < iterations; ++i) {
        double new_real = pow(real, 2) - imag + x / WIDTH * 3.0 - 2.0;
        double new_imag = 2 * real * imag + y / HEIGHT * 2.0 - 1.0;

        if (pow(new_real, 2) + pow(new_imag, 2) > 4.0) {
            break;
        }

        real = new_real;
        imag = new_imag;
    }

    if (i == MAX_ITERATIONS) {
        printf("(%d, %d) -> black\n", x, y);
    } else {
        printf("(%d, %d) -> %d\n", x, y, i);
    }
}

// Function to generate fractal image using multi-threading
void *thread_generate_fractal(void *arg) {
    int thread_id = *(int *) arg;
    int start_y = thread_id * HEIGHT / 4;
    int end_y = (thread_id + 1) * HEIGHT / 4;

    for (int y = start_y; y < end_y; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            generate_fractal(x, y, MAX_ITERATIONS);
        }
    }

    return NULL;
}

int main() {
    pthread_t threads[4];

    for (int i = 0; i < 4; ++i) {
        pthread_create(&threads[i], NULL, thread_generate_fractal, (void *) &i);
    }

    for (int i = 0; i < 4; ++i) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}