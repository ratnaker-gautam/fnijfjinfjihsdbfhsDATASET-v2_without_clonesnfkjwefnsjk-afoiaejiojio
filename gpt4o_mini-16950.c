//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 40
#define MAX_ITER 1000

typedef struct {
    int startY;
    int endY;
    char *output;
} ThreadData;

char* createFractal(int height, int width);
void* computeFractal(void* arg);
void displayFractal(char* fractal);

int main() {
    char* fractal = createFractal(HEIGHT, WIDTH);
    if (fractal == NULL) {
        fprintf(stderr, "Error allocating memory for fractal.\n");
        return 1;
    }

    pthread_t threads[4];
    ThreadData threadData[4];
    int segment_height = HEIGHT / 4;

    for (int i = 0; i < 4; i++) {
        threadData[i].startY = i * segment_height;
        threadData[i].endY = (i + 1) * segment_height;
        threadData[i].output = fractal;
        pthread_create(&threads[i], NULL, computeFractal, &threadData[i]);
    }

    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    displayFractal(fractal);
    free(fractal);

    return 0;
}

char* createFractal(int height, int width) {
    char* fractal = (char*) malloc(height * width * sizeof(char));
    if (fractal == NULL) {
        return NULL;
    }
    for (int i = 0; i < height * width; i++) {
        fractal[i] = ' ';
    }
    return fractal;
}

void* computeFractal(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int startY = data->startY;
    int endY = data->endY;
    char* output = data->output;

    for (int y = startY; y < endY; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double imag = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;
            double cReal = real;
            double cImag = imag;
            int n;
            for (n = 0; n < MAX_ITER; n++) {
                double r2 = real * real;
                double i2 = imag * imag;
                if (r2 + i2 > 4.0) break;
                imag = 2 * real * imag + cImag;
                real = r2 - i2 + cReal;
            }
            if (n == MAX_ITER) {
                output[y * WIDTH + x] = '#';  // Inside the Mandelbrot set
            } else {
                output[y * WIDTH + x] = ' ';  // Outside the Mandelbrot set
            }
        }
    }
    return NULL;
}

void displayFractal(char* fractal) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(fractal[y * WIDTH + x]);
        }
        putchar('\n');
    }
}