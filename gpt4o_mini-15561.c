//GPT-4o-mini DATASET v1.0 Category: Image Classification system ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_IMAGES 100
#define MAX_FEATURES 10
#define MAX_LABEL_SIZE 20

typedef struct {
    float features[MAX_FEATURES];
    char label[MAX_LABEL_SIZE];
} ImageData;

typedef struct {
    ImageData images[MAX_IMAGES];
    int count;
} ImageDatabase;

float euclidean_distance(float *features1, float *features2, int feature_count) {
    float distance = 0.0;
    for (int i = 0; i < feature_count; i++) {
        distance += pow(features1[i] - features2[i], 2);
    }
    return sqrt(distance);
}

void add_image_to_database(ImageDatabase *db, float *features, char *label) {
    if (db->count < MAX_IMAGES) {
        for (int i = 0; i < MAX_FEATURES; i++) {
            db->images[db->count].features[i] = features[i];
        }
        strncpy(db->images[db->count].label, label, MAX_LABEL_SIZE);
        db->count++;
    } else {
        printf("Database is full. Cannot add more images.\n");
    }
}

char* classify_image(ImageDatabase *db, float *features, int k) {
    float distances[MAX_IMAGES];
    char *nearest_labels[MAX_IMAGES];
    int nearest_count = 0;

    for (int i = 0; i < db->count; i++) {
        distances[i] = euclidean_distance(db->images[i].features, features, MAX_FEATURES);
        nearest_labels[i] = db->images[i].label;
    }

    for (int i = 0; i < k; i++) {
        for (int j = i + 1; j < db->count; j++) {
            if (distances[i] > distances[j]) {
                // Swap distances
                float temp_distance = distances[i];
                distances[i] = distances[j];
                distances[j] = temp_distance;

                // Swap labels
                char *temp_label = nearest_labels[i];
                nearest_labels[i] = nearest_labels[j];
                nearest_labels[j] = temp_label;
            }
        }
    }

    // Count the votes for the nearest k neighbors
    int count[MAX_IMAGES] = {0};
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < db->count; j++) {
            if (strcmp(nearest_labels[i], db->images[j].label) == 0) {
                count[j]++;
            }
        }
    }

    // Determine the most common label
    int max_count = -1;
    char *predicted_label = NULL;
    for (int i = 0; i < db->count; i++) {
        if (count[i] > max_count) {
            max_count = count[i];
            predicted_label = db->images[i].label;
        }
    }

    return predicted_label;
}

int main() {
    ImageDatabase db;
    db.count = 0;

    float img1_features[MAX_FEATURES] = {1.0, 2.0, 3.1, 4.4, 5.0, 6.3, 7.5, 8.0, 1.1, 2.2};
    float img2_features[MAX_FEATURES] = {1.5, 2.5, 3.2, 4.5, 5.5, 6.1, 7.0, 8.1, 1.3, 2.6};
    float img3_features[MAX_FEATURES] = {9.0, 8.0, 7.0, 6.0, 5.0, 4.0, 3.0, 2.0, 1.0, 0.0};

    add_image_to_database(&db, img1_features, "LabelA");
    add_image_to_database(&db, img2_features, "LabelA");
    add_image_to_database(&db, img3_features, "LabelB");

    float test_image[MAX_FEATURES] = {1.4, 2.4, 3.1, 4.5, 5.0, 6.2, 7.5, 8.0, 1.1, 2.3};
    int k = 2; // Number of neighbors to consider

    char *result = classify_image(&db, test_image, k);
    printf("Predicted label for the test image: %s\n", result);

    return 0;
}