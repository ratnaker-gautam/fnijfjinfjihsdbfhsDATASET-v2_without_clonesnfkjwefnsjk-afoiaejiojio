//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define PI 3.14159

// Function to print a beautiful poem
void print_poem(void) {
    char *poem = "The stars and moon shine bright, a celestial sight\n"
                  "The wind whispers through the trees, a gentle might\n"
                  "The sun sets in the west, a fiery sight\n"
                  "The world is full of beauty, a wondrous sight\n"
                  "The waves crash on the shore, a soothing sound\n"
                  "The flowers bloom in the field, a colorful ground\n"
                  "The sky is painted with hues, a vibrant round\n"
                  "The world is a canvas, a work of art\n"
                  "The beauty is all around, a masterpiece from the start\n";

    // Calculate the length of the poem
    int len = strlen(poem);

    // Print the poem with line breaks and formatting
    for (int i = 0; i < len; i++) {
        if (poem[i] == '\n') {
            putchar('\n');
        } else {
            putchar(poem[i]);
        }
    }
}

int main(void) {
    srand(time(NULL)); // Seed the random number generator

    // Generate a random number between 1 and 100
    int num = rand() % 100 + 1;

    // Print the poem based on the random number
    if (num < 25) {
        print_poem();
    } else if (num < 50) {
        print_poem();
    } else {
        print_poem();
    }

    return 0;
}