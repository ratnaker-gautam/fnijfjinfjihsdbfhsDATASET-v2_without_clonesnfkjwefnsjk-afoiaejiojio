//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: funny
#include <stdio.h>

// Just a friendly note from your favorite programmer:
// This program will create a funny pattern for you. 
// Let's dive in, shall we?

// Function to print "The Great Pyramid of LOL"
void printPyramid(int rows) {
    printf("\n\n🎉 Welcome to The Great Pyramid of LOL! 🎉\n\n");
    
    // Loop through each level of the pyramid
    for (int i = 1; i <= rows; i++) {
        // Print spaces before stars (to make it look all fancy)
        for (int j = rows; j > i; j--) {
            printf(" "); // Shhhh... the secret sauce is coming!
        }

        // Print stars in the current row
        for (int k = 1; k <= (2 * i - 1); k++) {
            // Check if we should print a star or just a good ol' smile
            if (k % 2 == 1) {
                printf("*"); // Star's gonna shine like your future!
            } else {
                printf("-"); // Smiling through the pain, folks!
            }
        }
        printf("\n"); // Get some fresh air, we're making a pyramid here!
    }
}

// Function to print a side of "Totally not a Rectangle"
void printRectangle(int width, int height) {
    printf("\n🤔 Behold! The Totally Not a Rectangle! 🖼️\n\n");

    // Loop through the height
    for (int i = 0; i < height; i++) {
        // Loop through the width
        for (int j = 0; j < width; j++) {
            // Print "☕" for coffee-loving folks, or just random characters
            if ((i + j) % 2 == 0) {
                printf("☕"); // Coffee is life! ☕
            } else {
                printf("🧊"); // Ice cubes? Sure! Why not.
            }
        }
        printf("\n"); // Because we need to breathe between lines!
    }
}

// Main function where the fun begins
int main() {
    int pyramidRows = 5; // Just 5 rows for simplicity... or laziness?
    int rectangleWidth = 10; // A nice width for the rectangle
    int rectangleHeight = 6; // And a comfy height

    // Let's start with the pyramid
    printPyramid(pyramidRows);

    // Now for some rectangle fun
    printRectangle(rectangleWidth, rectangleHeight);

    // The grand finale! 🎆
    printf("\n🎇 Thanks for attending this 'programmer's comedy show'! 🎇\n");
    printf("🔥 Remember: Mode = Semi-Charmed Life! 🔥\n");

    return 0; // That's it, folks! See you next time!
}