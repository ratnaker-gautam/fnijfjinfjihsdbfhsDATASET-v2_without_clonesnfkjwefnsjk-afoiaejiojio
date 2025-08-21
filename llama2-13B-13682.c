//LLAMA2-13B DATASET v1.0 Category: Image Classification system ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <float.h>

#define N_CLASSES 10

typedef struct {
    char name[20];
    int weight[N_CLASSES];
} class_t;

typedef struct {
    char image[100];
    int label;
} image_t;

int main() {
    class_t classes[N_CLASSES] = {
        {"cat", {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}},
        {"dog", {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}},
        {"car", {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}},
        {"tree", {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}},
        {"house", {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}},
        {"sun", {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}},
        {"moon", {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}},
        {"water", {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}},
        {"fire", {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}},
        {"air", {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}}
    };

    image_t images[10] = {
        {"cat.jpg", 1},
        {"dog.jpg", 2},
        {"car.jpg", 3},
        {"tree.jpg", 4},
        {"house.jpg", 5},
        {"sun.jpg", 6},
        {"moon.jpg", 7},
        {"water.jpg", 8},
        {"fire.jpg", 9}
    };

    int correct = 0;

    for (int i = 0; i < 10; i++) {
        int label = (int) classes[images[i].label].weight[images[i].label];
        printf("Image %d: %s (label %d)\n", i, images[i].image, label);

        if (label == images[i].label) {
            correct++;
        }
    }

    printf("Correct: %d\n", correct);

    return 0;
}