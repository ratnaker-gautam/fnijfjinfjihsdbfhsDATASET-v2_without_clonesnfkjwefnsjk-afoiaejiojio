//Falcon2-11B DATASET v1.0 Category: Pixel Art Generator ; Style: real-life
#include <stdio.h>

int main() {
    int width = 20;
    int height = 20;
    int x = 0;
    int y = 0;
    char color = 'B'; // Background color

    printf("Cats Pixel Art\n");
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (i == 0 || i == height - 1 || j == 0 || j == width - 1) {
                color = 'W'; // White color for borders
            }
            printf(" %c", color);
        }
        printf("\n");
    }

    for (int i = 1; i < height - 1; i++) {
        for (int j = 1; j < width - 1; j++) {
            if (i == 1 || i == height - 2 || j == 1 || j == width - 2) {
                color = 'B'; // Background color for corners
            }
            else {
                color = 'G'; // Green color for inner pixels
            }
            printf(" %c", color);
        }
        printf("\n");
    }

    for (int i = 1; i < height - 1; i++) {
        for (int j = 1; j < width - 1; j++) {
            if (i == height - 2 || j == width - 2) {
                color = 'R'; // Red color for top-right pixel
            }
            else {
                color = 'G'; // Green color for inner pixels
            }
            printf(" %c", color);
        }
        printf("\n");
    }

    for (int i = 1; i < height - 1; i++) {
        for (int j = 1; j < width - 1; j++) {
            if (i == 1 || j == width - 2) {
                color = 'R'; // Red color for top-left pixel
            }
            else {
                color = 'B'; // Background color for inner pixels
            }
            printf(" %c", color);
        }
        printf("\n");
    }

    return 0;
}