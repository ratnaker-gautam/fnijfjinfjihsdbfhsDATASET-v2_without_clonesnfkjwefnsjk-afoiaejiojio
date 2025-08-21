//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_THREADS 4
#define HEIGHT 100
#define WIDTH 100

struct pixel {
    int x;
    int y;
    int color;
};

void *draw_pixel(void *arg) {
    struct pixel *pixel_data = (struct pixel *) arg;
    int x = pixel_data->x;
    int y = pixel_data->y;
    int color = pixel_data->color;
    for (int i = 0; i < 5; i++) {
        printf("\033[0;31m");
        for (int j = 0; j < 5; j++) {
            printf("\033[0;%d;%d;%dm ", (color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF);
        }
        printf("\033[0m");
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct pixel pixel_data[HEIGHT * WIDTH];
    int x, y, color;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            color = rand() % 0x1000000;
            pixel_data[y * WIDTH + x].x = x;
            pixel_data[y * WIDTH + x].y = y;
            pixel_data[y * WIDTH + x].color = color;
        }
    }
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, draw_pixel, (void *) &pixel_data[i * HEIGHT * WIDTH / NUM_THREADS]);
    }
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    return 0;
}