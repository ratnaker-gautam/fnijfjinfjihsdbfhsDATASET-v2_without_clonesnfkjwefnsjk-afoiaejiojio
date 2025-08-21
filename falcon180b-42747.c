//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

int main() {

    // Set the seed for the random number generator
    srand(time(NULL));

    // Define the pattern to be printed
    char pattern1[] = "I love you";
    char pattern2[] = "You are my world";
    char pattern3[] = "I am yours forever";

    // Define the size of the pattern
    int size1 = strlen(pattern1);
    int size2 = strlen(pattern2);
    int size3 = strlen(pattern3);

    // Define the number of rows and columns for the pattern
    int rows = 10;
    int columns = 20;

    // Define the font size and color
    int font_size = 30;
    char font_color[] = "\e[1;31m";

    // Define the background color
    char background_color[] = "\e[40m";

    // Loop through each row and column
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {

            // Print the background color for each cell
            printf("%s", background_color);

            // Print the pattern in a random order
            int pattern_index = rand() % 3;

            switch (pattern_index) {
                case 0:
                    printf("%s", pattern1);
                    break;
                case 1:
                    printf("%s", pattern2);
                    break;
                case 2:
                    printf("%s", pattern3);
                    break;
            }

            // Print a heart symbol at the end of each row
            if (j == columns - 1) {
                printf("%s\e[0m\n", font_color);
            }
        }
        printf("\n");
    }

    return 0;
}