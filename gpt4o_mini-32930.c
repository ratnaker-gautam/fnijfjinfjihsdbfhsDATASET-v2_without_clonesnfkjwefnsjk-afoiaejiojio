//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: imaginative
#include <stdio.h>

void printSky(int n) {
    // Loop through the rows to form the enchanting sky
    for (int i = 0; i < n; i++) {
        // In each row, we print a sprinkling of stars
        for (int j = 0; j < n - i - 1; j++) {
            printf(" "); // Create spaces for alignment
        }
        for (int j = 0; j < (2 * i + 1); j++) {
            if (j % 2 == 0) {
                printf("*"); // Stars shine brightly!
            } else {
                printf(" "); // Gaps of celestial void
            }
        }
        printf("\n"); // Move to the next line to continue the show
    }
}

// The ground holds the mighty castle's foundation
void printGround(int n) {
    for (int i = 0; i < n; i++) {
        printf("_ "); // The firm base of the castle
    }
    printf("\n");
}

// The castle is formed by glorious towers
void printCastle(int height, int width) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            // Towers will be represented with '|'
            if (j == 0 || j == (width - 1)) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("  "); // Extra spacing for grandeur
        for (int j = 0; j < width; j++) {
            // The castle walls represented with '-'
            if (j == 0 || j == (width - 1)) {
                printf("-"); // Another castle boundary
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void printLights(int width) {
    for (int i = 0; i < width; i++) {
        // Decorative lights on the castle
        if (i % 2 == 0) {
            printf("*");
        } else {
            printf(" ");
        }
    }
    printf("\n");
}

int main() {
    // Welcome to our enchanted world
    printf("** Welcome to the Enchanted Castle Night Sky! **\n\n");

    int height = 5; // Height of the sky
    int castleHeight = 4; // The height of the castle
    int castleWidth = 9; // The width of the castle
    
    // Create the starry night
    printSky(height);
    
    // Create the castle ground
    printGround(castleWidth);

    // Create the castle structure
    printCastle(castleHeight, castleWidth);
    
    // Add decorative lights to illuminate the dark
    printLights(castleWidth);
    
    // Let's end our journey under the mystical night sky
    printf("\n** The stars twinkle, and the journey ends here. **\n");

    return 0;
}