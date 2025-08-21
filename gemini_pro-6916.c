//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Image dimensions
#define WIDTH 512
#define HEIGHT 512

// Image data type
typedef unsigned char pixel_t;

// Image data
pixel_t image[WIDTH * HEIGHT];

// Thread data structure
typedef struct {
    int start_row;
    int end_row;
    int operation;
    float value;
} thread_data_t;

// Thread function
void *thread_function(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;

    // Get the thread's start and end rows
    int start_row = data->start_row;
    int end_row = data->end_row;

    // Get the thread's operation and value
    int operation = data->operation;
    float value = data->value;

    // Perform the operation on the image data
    for (int row = start_row; row < end_row; row++) {
        for (int col = 0; col < WIDTH; col++) {
            int index = row * WIDTH + col;
            switch (operation) {
                case 0: // Flip vertically
                    image[index] = 255 - image[index];
                    break;
                case 1: // Change brightness
                    image[index] = (int)(image[index] + value);
                    if (image[index] > 255) image[index] = 255;
                    if (image[index] < 0) image[index] = 0;
                    break;
                case 2: // Change contrast
                    image[index] = (int)(image[index] * value);
                    if (image[index] > 255) image[index] = 255;
                    if (image[index] < 0) image[index] = 0;
                    break;
            }
        }
    }

    return NULL;
}

int main() {
    // Load the image data from a file
    FILE *file = fopen("image.raw", "rb");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }
    fread(image, sizeof(pixel_t), WIDTH * HEIGHT, file);
    fclose(file);

    // Create a thread pool
    pthread_t threads[4];

    // Create thread data structures
    thread_data_t data[4];

    // Divide the image into four equal parts
    int rows_per_thread = HEIGHT / 4;

    // Create threads
    for (int i = 0; i < 4; i++) {
        data[i].start_row = i * rows_per_thread;
        data[i].end_row = (i + 1) * rows_per_thread;
        data[i].operation = i;
        data[i].value = 0.5;
        pthread_create(&threads[i], NULL, thread_function, &data[i]);
    }

    // Join threads
    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    // Save the modified image data to a file
    file = fopen("modified_image.raw", "wb");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }
    fwrite(image, sizeof(pixel_t), WIDTH * HEIGHT, file);
    fclose(file);

    return EXIT_SUCCESS;
}