//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define ROWS 10
#define COLS 10
#define MAX_CLASSES 10

typedef struct {
    char name[20];
    int count;
} Class;

void init_classes(Class classes[], int num_classes) {
    for (int i = 0; i < num_classes; i++) {
        sprintf(classes[i].name, "Class %d", i + 1);
        classes[i].count = 0;
    }
}

void display_classes(Class classes[], int num_classes) {
    for (int i = 0; i < num_classes; i++) {
        printf("%s: %d\n", classes[i].name, classes[i].count);
    }
}

int get_random_class(Class classes[], int num_classes) {
    return rand() % num_classes;
}

int main() {
    srand(time(NULL));

    Class classes[MAX_CLASSES];
    int num_classes = 5;
    init_classes(classes, num_classes);

    int image[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            image[i][j] = rand() % 256;
        }
    }

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int class_id = get_random_class(classes, num_classes);
            classes[class_id].count++;
            if (image[i][j] < 128) {
                image[i][j] = 0;
            } else {
                image[i][j] = 255;
            }
        }
    }

    display_classes(classes, num_classes);

    return 0;
}