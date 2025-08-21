//GPT-4o-mini DATASET v1.0 Category: Image Classification system ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_IMAGES 100
#define FEATURE_DIM 3  // For simplicity, we'll assume image features are represented in 3 dimensions (e.g., color, size, shape)
#define K 3  // Number of nearest neighbors

typedef struct {
    double features[FEATURE_DIM];
    char label[20];
} ImageData;

// Function to calculate Euclidean distance between two images' features
double euclidean_distance(double *f1, double *f2) {
    double distance = 0.0;
    for (int i = 0; i < FEATURE_DIM; i++) {
        distance += pow(f1[i] - f2[i], 2);
    }
    return sqrt(distance);
}

// Function to classify an array of images using k-NN
void classify_image(ImageData images[], int num_images, double *query_image, char *predicted_label) {
    double distances[MAX_IMAGES];
    int sorted_indices[MAX_IMAGES];

    // Calculate distances from the query image to all dataset images
    for (int i = 0; i < num_images; i++) {
        distances[i] = euclidean_distance(images[i].features, query_image);
        sorted_indices[i] = i;
    }

    // Sort distances (simple Bubble Sort for educational purposes)
    for (int i = 0; i < num_images - 1; i++) {
        for (int j = 0; j < num_images - i - 1; j++) {
            if (distances[sorted_indices[j]] > distances[sorted_indices[j + 1]]) {
                int temp = sorted_indices[j];
                sorted_indices[j] = sorted_indices[j + 1];
                sorted_indices[j + 1] = temp;
            }
        }
    }

    // Count votes for the top K neighbors
    int vote_count[MAX_IMAGES] = {0};
    for (int i = 0; i < K; i++) {
        int index = sorted_indices[i];
        vote_count[index] += 1;
    }

    // Find the label with the highest votes
    int max_votes = 0;
    for (int i = 0; i < num_images; i++) {
        if (vote_count[i] > max_votes) {
            max_votes = vote_count[i];
            strcpy(predicted_label, images[i].label);
        }
    }
}

int main() {
    ImageData images[MAX_IMAGES];
    int num_images = 5;

    // Manually entering image data (as an example)
    images[0] = (ImageData){{1.0, 2.0, 3.0}, "cat"};
    images[1] = (ImageData){{1.5, 2.5, 3.5}, "cat"};
    images[2] = (ImageData){{4.0, 5.0, 6.0}, "dog"};
    images[3] = (ImageData){{4.5, 5.5, 6.5}, "dog"};
    images[4] = (ImageData){{7.0, 8.0, 9.0}, "bird"};

    double query_image[FEATURE_DIM];
    char predicted_label[20];

    // Example input for a query image
    printf("Enter features of the query image (3 values): ");
    scanf("%lf %lf %lf", &query_image[0], &query_image[1], &query_image[2]);

    // Classification
    classify_image(images, num_images, query_image, predicted_label);

    printf("Predicted label for the query image: %s\n", predicted_label);

    return 0;
}