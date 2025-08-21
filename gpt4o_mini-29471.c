//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000
#define NUM_THREADS 4

typedef struct {
    int start_row;
    int end_row;
    unsigned char* image;
} FractalArgs;

void *generate_fractal(void *args) {
    FractalArgs *fractal_args = (FractalArgs *)args;
    int start_row = fractal_args->start_row;
    int end_row = fractal_args->end_row;
    unsigned char *image = fractal_args->image;

    for (int y = start_row; y < end_row; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double zx = 1.5 * (x - WIDTH / 2) / (0.5 * WIDTH);
            double zy = (y - HEIGHT / 2) / (0.5 * HEIGHT);
            int i;
            for (i = 0; i < MAX_ITER; i++) {
                double tmp = zx * zx - zy * zy + (x % 255) / 255.0; // add variety
                zy = 2.0 * zx * zy + (y % 255) / 255.0;
                zx = tmp;
                if (zx * zx + zy * zy > 4) break;
            }
            int pixel_index = (y * WIDTH + x) * 3;
            if (i == MAX_ITER) {
                image[pixel_index + 0] = 0; // R
                image[pixel_index + 1] = 0; // G
                image[pixel_index + 2] = 0; // B
            } else {
                image[pixel_index + 0] = (i % 8) * 32;   // Dynamic coloring for complexity
                image[pixel_index + 1] = (i % 16) * 16;
                image[pixel_index + 2] = (i % 32) * 8;
            }
        }
    }
    return NULL;
}

void save_image(const char *filename, unsigned char *image) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error: Cannot open file for writing.\n");
        return;
    }
    
    // Write a simple BMP header
    unsigned char bmpfileheader[14] = {'B', 'M', 0, 0, 0, 0, 0, 0, 54, 0, 0, 0, 0, 0};
    unsigned char bmpinfoheader[40] = {40, 0, 0, 0, WIDTH & 0xFF, (WIDTH >> 8) & 0xFF, (WIDTH >> 16) & 0xFF, (WIDTH >> 24) & 0xFF,
                                        HEIGHT & 0xFF, (HEIGHT >> 8) & 0xFF, (HEIGHT >> 16) & 0xFF, (HEIGHT >> 24) & 0xFF,
                                        1, 0, 24, 0};
    
    int filesize = 54 + 3 * WIDTH * HEIGHT;    
    bmpfileheader[2] = (unsigned char)(filesize);
    bmpfileheader[3] = (unsigned char)(filesize >> 8);
    bmpfileheader[4] = (unsigned char)(filesize >> 16);
    bmpfileheader[5] = (unsigned char)(filesize >> 24);

    fwrite(bmpfileheader, sizeof(unsigned char), 14, fp);
    fwrite(bmpinfoheader, sizeof(unsigned char), 40, fp);
    fwrite(image, sizeof(unsigned char), 3 * WIDTH * HEIGHT, fp);
    
    fclose(fp);
}

int main() {
    unsigned char *image = malloc(3 * WIDTH * HEIGHT);
    if (!image) {
        fprintf(stderr, "Error: Could not allocate memory for image\n");
        return -1;
    }
    memset(image, 0, 3 * WIDTH * HEIGHT);
    
    pthread_t threads[NUM_THREADS];
    FractalArgs args[NUM_THREADS];
    int rows_per_thread = HEIGHT / NUM_THREADS;

    for (int i = 0; i < NUM_THREADS; i++) {
        args[i].start_row = i * rows_per_thread;
        args[i].end_row = (i == NUM_THREADS - 1) ? HEIGHT : (i + 1) * rows_per_thread;
        args[i].image = image;
        pthread_create(&threads[i], NULL, generate_fractal, (void *)&args[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    save_image("fractal.bmp", image);
    free(image);
    printf("Fractal generated and saved to fractal.bmp\n");
    return 0;
}