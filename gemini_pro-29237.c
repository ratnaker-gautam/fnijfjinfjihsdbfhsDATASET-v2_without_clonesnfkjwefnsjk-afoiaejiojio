//GEMINI-pro DATASET v1.0 Category: Image Classification system ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>

#define MAX_LABELS 10
#define MAX_FEATURES 100

typedef struct {
    char *label;
    double features[MAX_FEATURES];
} Image;

int main() {
    Image images[10] = {
        { "rose", { 1.0, 0.5, 0.2, 0.3, 0.4 } },
        { "daisy", { 0.5, 1.0, 0.2, 0.3, 0.4 } },
        { "sunflower", { 0.2, 0.5, 1.0, 0.3, 0.4 } },
        { "daisy", { 0.3, 0.5, 0.2, 1.0, 0.4 } },
        { "sunflower", { 0.4, 0.5, 0.2, 0.3, 1.0 } },
        { "rose", { 1.0, 0.5, 0.2, 0.3, 0.4 } },
        { "daisy", { 0.5, 1.0, 0.2, 0.3, 0.4 } },
        { "sunflower", { 0.2, 0.5, 1.0, 0.3, 0.4 } },
        { "daisy", { 0.3, 0.5, 0.2, 1.0, 0.4 } },
        { "sunflower", { 0.4, 0.5, 0.2, 0.3, 1.0 } },
    };

    char *labels[MAX_LABELS] = { "rose", "daisy", "sunflower" };
    int num_labels = 3;

    double distances[MAX_LABELS][MAX_FEATURES];

    for (int i = 0; i < num_labels; i++) {
        for (int j = 0; j < MAX_FEATURES; j++) {
            distances[i][j] = 0.0;
        }
    }

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 3; j++) {
            for (int k = 0; k < MAX_FEATURES; k++) {
                distances[j][k] += pow(images[i].features[k] - images[i].features[k], 2);
            }
        }
    }

    int closest_label_index = -1;
    double closest_distance = -1.0;

    for (int i = 0; i < num_labels; i++) {
        double distance = 0.0;
        for (int j = 0; j < MAX_FEATURES; j++) {
            distance += distances[i][j];
        }
        if (distance < closest_distance || closest_distance == -1.0) {
            closest_distance = distance;
            closest_label_index = i;
        }
    }

    printf("The closest label is %s with a distance of %f.\n", labels[closest_label_index], closest_distance);

    return 0;
}