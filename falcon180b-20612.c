//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <limits.h>

#define NUM_THREADS 4
#define MAX_IMAGES 1000

typedef struct {
    int id;
    char *filename;
    int label;
} image_t;

image_t images[MAX_IMAGES];
int num_images = 0;

void *classify_image(void *arg) {
    image_t *image = arg;
    int i, j;
    double sum = 0.0;

    // Convert image to grayscale
    for (i = 0; i < image->label; i++) {
        for (j = 0; j < image->label; j++) {
            sum += (double)image->filename[i * image->label + j] / 255.0;
        }
    }

    // Classify image based on grayscale value
    if (sum < 0.5) {
        printf("Image %s is dark\n", image->filename);
    } else {
        printf("Image %s is light\n", image->filename);
    }

    pthread_exit(NULL);
}

void add_image(char *filename, int label) {
    if (num_images >= MAX_IMAGES) {
        printf("Maximum number of images reached\n");
        return;
    }

    image_t *image = &images[num_images];
    image->id = num_images;
    image->filename = filename;
    image->label = label;
    num_images++;
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];

    // Add images
    add_image("image1.jpg", 500);
    add_image("image2.jpg", 600);
    add_image("image3.jpg", 700);

    // Create threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, classify_image, &images[i]);
    }

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}