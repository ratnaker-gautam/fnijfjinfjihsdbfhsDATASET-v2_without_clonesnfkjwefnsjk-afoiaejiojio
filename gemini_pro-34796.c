//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// A happy little function that prints a random number between 1 and 100.
void paintRandomNumber() {
    printf("%d ", 1 + rand() % 100);
}

// A happy little function that paints a happy little tree.
void paintTree(int height) {
    if (height <= 0) {
        return;
    }

    // Paint the trunk.
    for (int i = 0; i < height; i++) {
        printf("|");
    }

    // Paint the leaves.
    for (int i = 0; i < height; i++) {
        printf("  ");
    }

    // Paint the next branch.
    paintTree(height - 1);
}

// A happy little function that paints a happy little forest.
void paintForest(int numTrees) {
    if (numTrees <= 0) {
        return;
    }

    // Paint a happy little tree.
    paintTree(rand() % 10 + 1);

    // Paint a happy little space between trees.
    printf(" ");

    // Paint the next happy little tree.
    paintForest(numTrees - 1);
}

// The happy little main function.
int main() {
    // Initialize the random number generator.
    srand(time(NULL));

    // Paint a happy little forest.
    paintForest(5);

    // Print a happy little newline.
    printf("\n");

    return 0;
}