//LLAMA2-13B DATASET v1.0 Category: Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define PI 3.14159

int main() {
    int i, j, k;
    float x, y, z;
    char str[50];

    // Initialize variables
    for (i = 0; i < 100; i++) {
        x = (float)rand() / RAND_MAX;
        y = (float)rand() / RAND_MAX;
        z = (float)rand() / RAND_MAX;
        sprintf(str, "%.2f %.2f %.2f", x, y, z);
        printf("%s\n", str);
    }

    // Generate a peaceful landscape
    for (i = 0; i < 100; i++) {
        x = (float)rand() / RAND_MAX;
        y = (float)rand() / RAND_MAX;
        z = (float)rand() / RAND_MAX;
        if (x * x + y * y + z * z < 10) {
            printf("Peaceful landscape with hills and valleys\n");
        } else {
            printf("Open sky with scattered clouds\n");
        }
    }

    // Generate a peaceful forest
    for (i = 0; i < 100; i++) {
        x = (float)rand() / RAND_MAX;
        y = (float)rand() / RAND_MAX;
        z = (float)rand() / RAND_MAX;
        if (x * x + y * y + z * z < 10) {
            printf("Peaceful forest with tall trees\n");
        } else {
            printf("Open meadow with wildflowers\n");
        }
    }

    // Generate a peaceful river
    for (i = 0; i < 100; i++) {
        x = (float)rand() / RAND_MAX;
        y = (float)rand() / RAND_MAX;
        z = (float)rand() / RAND_MAX;
        if (x * x + y * y + z * z < 10) {
            printf("Peaceful river with gentle currents\n");
        } else {
            printf("Calm lake with fish swimming beneath the surface\n");
        }
    }

    return 0;
}