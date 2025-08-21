//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <math.h>

#define MAX_THREADS 8

typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

typedef struct {
    Image *image;
    int start_row;
    int end_row;
    int operation;
    int value;
} ThreadArgs;

void *image_editor_thread(void *args) {
    ThreadArgs *thread_args = (ThreadArgs *)args;
    Image *image = thread_args->image;
    int start_row = thread_args->start_row;
    int end_row = thread_args->end_row;
    int operation = thread_args->operation;
    int value = thread_args->value;

    for (int row = start_row; row < end_row; row++) {
        for (int col = 0; col < image->width; col++) {
            unsigned char *pixel = &image->data[row * image->width + col];
            switch (operation) {
                case 0: // Invert
                    *pixel = 255 - *pixel;
                    break;
                case 1: // Brighten
                    *pixel = fmin(*pixel + value, 255);
                    break;
                case 2: // Darken
                    *pixel = fmax(*pixel - value, 0);
                    break;
                case 3: // Sepia
                    float sepia_red = *pixel * 0.393;
                    float sepia_green = *pixel * 0.769;
                    float sepia_blue = *pixel * 0.189;
                    *pixel = fmin(sepia_red + sepia_green + sepia_blue, 255);
                    break;
            }
        }
    }

    return NULL;
}

Image *image_editor(Image *image, int operation, int value) {
    int num_threads = fmin(MAX_THREADS, image->height);
    pthread_t threads[num_threads];
    ThreadArgs thread_args[num_threads];

    for (int i = 0; i < num_threads; i++) {
        thread_args[i].image = image;
        thread_args[i].start_row = i * (image->height / num_threads);
        thread_args[i].end_row = fmin((i + 1) * (image->height / num_threads), image->height);
        thread_args[i].operation = operation;
        thread_args[i].value = value;
        pthread_create(&threads[i], NULL, image_editor_thread, &thread_args[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return image;
}

int main() {
    // Load the image from a file
    Image image;
    FILE *fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        printf("Error: Could not open the image file.\n");
        return 1;
    }
    fread(&image.width, sizeof(int), 1, fp);
    fread(&image.height, sizeof(int), 1, fp);
    image.data = malloc(image.width * image.height);
    fread(image.data, sizeof(unsigned char), image.width * image.height, fp);
    fclose(fp);

    // Perform the image editing operation
    int operation;
    int value;
    printf("Enter the image editing operation (0: Invert, 1: Brighten, 2: Darken, 3: Sepia): ");
    scanf("%d", &operation);
    if (operation == 1 || operation == 2) {
        printf("Enter the value: ");
        scanf("%d", &value);
    }
    Image *edited_image = image_editor(&image, operation, value);

    // Save the edited image to a file
    fp = fopen("edited_image.bmp", "wb");
    if (fp == NULL) {
        printf("Error: Could not open the output file.\n");
        return 1;
    }
    fwrite(&edited_image->width, sizeof(int), 1, fp);
    fwrite(&edited_image->height, sizeof(int), 1, fp);
    fwrite(edited_image->data, sizeof(unsigned char), edited_image->width * edited_image->height, fp);
    fclose(fp);

    // Free the allocated memory
    free(image.data);
    free(edited_image->data);

    return 0;
}