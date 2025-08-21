//GPT-4o-mini DATASET v1.0 Category: Image Classification system ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

// Struct to hold image data
typedef struct {
    char *filename;
    int label;
} Image;

// Function prototypes
void *load_image(void *arg);
void *process_image(void *arg);
void classify_image(const char *image_data);

// Number of images to load
#define NUM_IMAGES 5

// Array to hold image structures
Image images[NUM_IMAGES] = {
    {"image1.jpg", 0},
    {"image2.jpg", 1},
    {"image3.jpg", 2},
    {"image4.jpg", 3},
    {"image5.jpg", 4}
};

int main() {
    pthread_t load_threads[NUM_IMAGES];
    pthread_t process_threads[NUM_IMAGES];

    // Load images asynchronously
    for (int i = 0; i < NUM_IMAGES; i++) {
        pthread_create(&load_threads[i], NULL, load_image, (void*)&images[i]);
    }

    // Waiting for load threads to finish
    for (int i = 0; i < NUM_IMAGES; i++) {
        pthread_join(load_threads[i], NULL);
    }

    // Process images asynchronously
    for (int i = 0; i < NUM_IMAGES; i++) {
        pthread_create(&process_threads[i], NULL, process_image, (void*)&images[i]);
    }

    // Waiting for process threads to finish
    for (int i = 0; i < NUM_IMAGES; i++) {
        pthread_join(process_threads[i], NULL);
    }

    printf("All images processed successfully!\n");
    return 0;
}

// Function to load image data
void *load_image(void *arg) {
    Image *image = (Image*)arg;
    printf("Loading image: %s\n", image->filename);
    
    // Simulate loading time
    sleep(1);
    
    // Here, normally we would actually load the image file
    printf("Image loaded: %s\n", image->filename);
    
    return NULL;
}

// Function to process image data
void *process_image(void *arg) {
    Image *image = (Image*)arg;
    printf("Processing image: %s\n", image->filename);
    
    // Simulating image processing
    sleep(2);

    // Simulate classification
    classify_image(image->filename);

    return NULL;
}

// Image classification based on filename
void classify_image(const char *image_data) {
    if (strstr(image_data, "1") != NULL) {
        printf("Classified %s as Category 1\n", image_data);
    } else if (strstr(image_data, "2") != NULL) {
        printf("Classified %s as Category 2\n", image_data);
    } else if (strstr(image_data, "3") != NULL) {
        printf("Classified %s as Category 3\n", image_data);
    } else if (strstr(image_data, "4") != NULL) {
        printf("Classified %s as Category 4\n", image_data);
    } else {
        printf("Classified %s as Unknown Category\n", image_data);
    }
}