//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_PIXELS 100000

typedef struct {
    int x, y;
    int r, g, b;
} Pixel;

Pixel *image;
int width, height;

void *thread_func(void *param) {
    int thread_id = *(int *)param;
    int start_row = thread_id * height / MAX_THREADS;
    int end_row = (thread_id + 1) * height / MAX_THREADS - 1;

    for (int i = start_row; i <= end_row; i++) {
        for (int j = 0; j < width; j++) {
            // Apply some image processing filter here
            image[i * width + j].r = 0;
            image[i * width + j].g = 0;
            image[i * width + j].b = 0;
        }
    }

    return NULL;
}

int main() {
    FILE *fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        printf("Error opening image file.\n");
        exit(1);
    }

    fseek(fp, 18, SEEK_SET);
    fread(&width, sizeof(int), 1, fp);
    fread(&height, sizeof(int), 1, fp);

    image = (Pixel *)malloc(width * height * sizeof(Pixel));

    fseek(fp, 54, SEEK_SET);
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            fread(&image[i * width + j].r, sizeof(int), 1, fp);
            fread(&image[i * width + j].g, sizeof(int), 1, fp);
            fread(&image[i * width + j].b, sizeof(int), 1, fp);
        }
    }

    fclose(fp);

    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Image processing completed.\n");

    return 0;
}