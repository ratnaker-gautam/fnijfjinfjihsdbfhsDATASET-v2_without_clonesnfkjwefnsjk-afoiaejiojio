//GPT-4o-mini DATASET v1.0 Category: Image Classification system ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_IMAGES 100
#define IMAGE_SIZE 64 // Assuming 8x8 images for simplicity
#define NUM_CLASSES 10

typedef struct {
    float features[IMAGE_SIZE];
    int label;
} Image;

Image dataset[MAX_IMAGES];
int dataset_size = 0;

// Function prototypes
void load_images();
float euclidean_distance(float *a, float *b);
int classify_image(float *input_image, int k);
void print_image(float *image);
void scan_image(float *image);

int main() {
    load_images();
    float input_image[IMAGE_SIZE];
    
    printf("Enter the pixel values for the test image:\n");
    scan_image(input_image);
    
    int k = 3; // Specify the number of nearest neighbors
    int predicted_label = classify_image(input_image, k);
    printf("Predicted label: %d\n", predicted_label);
    
    return 0;
}

void load_images() {
    // Load a mock dataset for illustration
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < IMAGE_SIZE; j++) {
            dataset[i].features[j] = (float)(rand() % 256) / 255.0;
        }
        dataset[i].label = i; // Assigning labels from 0 to 9
    }
    dataset_size = 10;
}

float euclidean_distance(float *a, float *b) {
    float sum = 0.0;
    for (int i = 0; i < IMAGE_SIZE; i++) {
        sum += (a[i] - b[i]) * (a[i] - b[i]);
    }
    return sqrt(sum);
}

int classify_image(float *input_image, int k) {
    int nearest_labels[MAX_IMAGES];
    float nearest_distances[MAX_IMAGES];

    for (int i = 0; i < dataset_size; i++) {
        nearest_distances[i] = euclidean_distance(input_image, dataset[i].features);
        nearest_labels[i] = dataset[i].label;
    }

    for (int i = 0; i < k; i++) {
        for (int j = i + 1; j < dataset_size; j++) {
            if (nearest_distances[i] > nearest_distances[j]) {
                float temp_dist = nearest_distances[i];
                int temp_label = nearest_labels[i];
                nearest_distances[i] = nearest_distances[j];
                nearest_labels[i] = nearest_labels[j];
                nearest_distances[j] = temp_dist;
                nearest_labels[j] = temp_label;
            }
        }
    }

    int count[NUM_CLASSES] = {0};
    for (int i = 0; i < k; i++) {
        count[nearest_labels[i]]++;
    }

    int max_count = count[0];
    int predicted_label = 0;
    for (int i = 1; i < NUM_CLASSES; i++) {
        if (count[i] > max_count) {
            max_count = count[i];
            predicted_label = i;
        }
    }

    return predicted_label;
}

void print_image(float *image) {
    for (int i = 0; i < IMAGE_SIZE; i++) {
        if (i % 8 == 0) printf("\n");
        printf("%.2f ", image[i]);
    }
    printf("\n");
}

void scan_image(float *image) {
    for (int i = 0; i < IMAGE_SIZE; i++) {
        scanf("%f", &image[i]);
    }
}