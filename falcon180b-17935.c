//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30

// Function to print the border
void drawBorder(int width, int height) {
    int i, j;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            printf("* ");
        }
        printf("\n");
    }
}

// Function to print the happy face
void printHappyFace(int x, int y) {
    printf("  _____ \n");
    printf(" /     \\ \n");
    printf("|  O    O |\n");
    printf("|       |\n");
    printf("|       |\n");
    printf("|       |\n");
    printf("| \\___/ |\n");
    printf(" \\_____/ \n");
}

int main() {
    srand(time(NULL));
    int width = WIDTH, height = HEIGHT;
    int i, j;

    // Print the border
    drawBorder(width, height);

    // Print the happy face
    int x = rand() % (height - 6) + 2;
    int y = rand() % (width - 8) + 2;
    printHappyFace(x, y);

    // Print some happy messages
    printf("\n");
    printf("Happy programming!\n");
    printf("May your code always compile and run without errors.\n");

    return 0;
}