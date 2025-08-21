//GEMINI-pro DATASET v1.0 Category: Image Classification system ; Style: retro
// Welcome to the Retro Image Classification System!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Declare our pixelated image data
const char *image[] = {
    "   _    _  ",
    "  (_)->(_)__",
    "  /  (_)___/",
    "  `--'      "
};

// Our trusty image classifier
char classify(char **image) {
    // Scan the image from top to bottom
    for (int y = 0; y < 4; y++) {
        // Check each pixel in the row
        for (int x = 0; x < strlen(image[y]); x++) {
            // If we find a dash, it's an ASCII art guitar!
            if (image[y][x] == '-')
                return 'G';
        }
    }

    // If no guitar was found, it must be a pineapple
    return 'P';
}

int main() {
    // Display the ASCII art image
    for (int y = 0; y < 4; y++)
        printf("%s\n", image[y]);

    // Get the classification result
    char result = classify(image);

    // Print the result in our retro style
    printf("\nBehold, the image is classified as: ");
    switch (result) {
        case 'G':
            printf("🪗 ASCII Guitar!");
            break;
        case 'P':
            printf("🍍 Pineapple!");
            break;
    }

    printf("\n\nOur retro image classification system at your service!\n");
    return 0;
}