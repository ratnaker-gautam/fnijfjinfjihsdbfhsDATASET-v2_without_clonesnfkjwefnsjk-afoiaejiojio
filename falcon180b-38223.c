//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000
#define MAX_THREADS 8

typedef struct {
    int x, y;
} Point;

typedef struct {
    int id;
    Point start, end;
} ThreadData;

void drawPixel(int x, int y, int color) {
    printf("\033[48;2;%d;%d;%dm ", color, color, color);
    printf("\033[H");
    for (int i = 0; i < y; i++) {
        for (int j = 0; j < x; j++) {
            printf(" ");
        }
    }
}

int mandelbrot(double x, double y) {
    double real = 0, imag = 0;
    int iterations = 0;

    while (iterations < MAX_ITER && pow(real, 2.0) + pow(imag, 2.0) < 4.0) {
        double tempReal = pow(real, 2.0) - imag + x;
        double tempImag = 2.0 * real * imag + y;
        real = tempReal;
        imag = tempImag;
        iterations++;
    }

    return iterations;
}

void *threadFunction(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    int xStart = data->start.x;
    int xEnd = data->end.x;
    int y = data->start.y;

    for (int i = xStart; i <= xEnd; i++) {
        int iterations = mandelbrot(i, y);
        drawPixel(i, y, iterations % 8 + 30);
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    int numThreads = rand() % MAX_THREADS + 1;
    pthread_t threads[MAX_THREADS];
    ThreadData data[MAX_THREADS];

    for (int i = 0; i < numThreads; i++) {
        data[i].id = i + 1;
        data[i].start.x = rand() % WIDTH;
        data[i].start.y = rand() % HEIGHT;
        data[i].end.x = data[i].start.x + WIDTH / numThreads;
        data[i].end.y = data[i].start.y;

        pthread_create(&threads[i], NULL, threadFunction, &data[i]);
    }

    for (int i = 0; i < numThreads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}