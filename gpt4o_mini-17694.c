//GPT-4o-mini DATASET v1.0 Category: Image Classification system ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IMAGE_WIDTH 10
#define IMAGE_HEIGHT 10
#define NUM_CLASSES 2
#define NUM_IMAGES 5

typedef struct {
    unsigned char pixels[IMAGE_HEIGHT][IMAGE_WIDTH];
    int label;
} Image;

void create_image_dataset(Image *dataset) {
    for (int i = 0; i < NUM_IMAGES; i++) {
        int label = i % NUM_CLASSES;
        dataset[i].label = label;

        for (int j = 0; j < IMAGE_HEIGHT; j++) {
            for (int k = 0; k < IMAGE_WIDTH; k++) {
                dataset[i].pixels[j][k] = rand() % 256; // Random pixel values
            }
        }
    }
}

void display_image(const Image *image) {
    for (int j = 0; j < IMAGE_HEIGHT; j++) {
        for (int k = 0; k < IMAGE_WIDTH; k++) {
            printf("%4d ", image->pixels[j][k]);
        }
        printf("\n");
    }
    printf("Label: %d\n", image->label);
}

int compute_image_intensity(const Image *image) {
    int sum = 0;
    for (int j = 0; j < IMAGE_HEIGHT; j++) {
        for (int k = 0; k < IMAGE_WIDTH; k++) {
            sum += image->pixels[j][k];
        }
    }
    return sum / (IMAGE_WIDTH * IMAGE_HEIGHT); // Average intensity
}

const char* classify_image(const Image *image) {
    int intensity = compute_image_intensity(image);
    if (intensity < 128) {
        return "Class A"; // Darker images classified as Class A
    } else {
        return "Class B"; // Brighter images classified as Class B
    }
}

int main() {
    srand(time(NULL));
    Image dataset[NUM_IMAGES];

    // Create a dataset of images
    create_image_dataset(dataset);

    for (int i = 0; i < NUM_IMAGES; i++) {
        printf("Displaying Image %d:\n", i);
        display_image(&dataset[i]);

        const char* classification = classify_image(&dataset[i]);
        printf("Classification: %s\n\n", classification);
    }

    return 0;
}