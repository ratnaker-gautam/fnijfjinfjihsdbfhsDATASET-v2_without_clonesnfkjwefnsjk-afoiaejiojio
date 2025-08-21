//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: romantic
#include <stdio.h>
#include <unistd.h>

void printHeart(int width) {
    int height = width / 2;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j <= width; j++) {
            // Heart shape logic
            if ((j >= width / 2 - i) && (j <= width / 2 + i)) {
                printf("*");
            } else if ((j >= width - 1 - (width / 2 - i)) && (j <= width - 1 - (width / 2 + i))) {
                printf("*");
            } else if (j == width / 2) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    for (int i = height / 2; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if ((j >= height / 2 - (i - height / 2)) && (j <= width - (height / 2 - (i - height / 2)))) {
                printf("*");
            }
            else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void printAnimatedHeart(int width) {
    for (int frame = 0; frame < 5; frame++) {
        printf("\033[H\033[J"); // Clear the screen
        printHeart(width);
        usleep(500000); // Sleep for 0.5 seconds
    }
}

int main() {
    int width = 40; // Define width for the heart

    printf("Drawing a heart...\n");
    printAnimatedHeart(width);

    printf("Love is in the air...\n\n");
    printf("I dedicate this heart to you, a symbol of love and affection.\n");
    printf("May our love grow stronger each day, just like this heart.\n");

    return 0;
}