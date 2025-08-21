//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 24
#define MAX_ITER 1000

typedef struct {
    int start_row;
    int end_row;
} ThreadData;

int mandelbrot(double real, double imaginary) {
    double z_real = 0.0, z_imaginary = 0.0;
    int iteration;
    
    for (iteration = 0; iteration < MAX_ITER; iteration++) {
        double z_real_squared = z_real * z_real;
        double z_imaginary_squared = z_imaginary * z_imaginary;

        if (z_real_squared + z_imaginary_squared > 4.0) {
            break;
        }
        
        z_imaginary = 2 * z_real * z_imaginary + imaginary;
        z_real = z_real_squared - z_imaginary_squared + real;
    }
    
    return iteration;
}

void* render_portion(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    
    for (int y = data->start_row; y < data->end_row; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double imaginary = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;
            int value = mandelbrot(real, imaginary);
            
            if (value >= MAX_ITER) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    
    return NULL;
}

int main() {
    pthread_t threads[4];
    ThreadData data[4];
    int rows_per_thread = HEIGHT / 4;

    for (int i = 0; i < 4; i++) {
        data[i].start_row = i * rows_per_thread;
        data[i].end_row = (i + 1) * rows_per_thread;
        
        // In case there's a remainder, add the last thread to fill it up
        if (i == 3 && HEIGHT % 4 != 0) {
            data[i].end_row += HEIGHT % 4;
        }
        
        pthread_create(&threads[i], NULL, render_portion, &data[i]);
    }

    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }
    
    return 0;
}