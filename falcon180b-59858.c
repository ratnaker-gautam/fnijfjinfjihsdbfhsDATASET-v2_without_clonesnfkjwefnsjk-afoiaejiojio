//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main() {

    // Seed the random number generator with the current time
    srand(time(NULL));

    // Define the width and height of the pattern
    int width = 100;
    int height = 50;

    // Define the maximum size of each shape
    int max_size = 10;

    // Define the minimum distance between shapes
    int min_distance = 2;

    // Define the number of shapes to generate
    int num_shapes = 100;

    // Create an array to hold the shapes
    struct shape {
        int x, y;
        int size;
    } shapes[num_shapes];

    // Generate the shapes
    for (int i = 0; i < num_shapes; i++) {
        shapes[i].x = rand() % width;
        shapes[i].y = rand() % height;
        shapes[i].size = rand() % max_size + 1;
    }

    // Sort the shapes by size
    for (int i = 0; i < num_shapes - 1; i++) {
        for (int j = i + 1; j < num_shapes; j++) {
            if (shapes[i].size > shapes[j].size) {
                int temp_x = shapes[i].x;
                int temp_y = shapes[i].y;
                int temp_size = shapes[i].size;

                shapes[i].x = shapes[j].x;
                shapes[i].y = shapes[j].y;
                shapes[i].size = shapes[j].size;

                shapes[j].x = temp_x;
                shapes[j].y = temp_y;
                shapes[j].size = temp_size;
            }
        }
    }

    // Print the pattern
    for (int i = 0; i < num_shapes; i++) {
        printf("Shape %d: x=%d, y=%d, size=%d\n", i + 1, shapes[i].x, shapes[i].y, shapes[i].size);
    }

    return 0;
}