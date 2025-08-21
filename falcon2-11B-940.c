//Falcon2-11B DATASET v1.0 Category: Pattern printing ; Style: thoughtful
#include <stdio.h>

int main() {
    // Declare and initialize a character array to hold the pattern
    char pattern[] = "Hello World!";

    // Declare and initialize an integer variable to count the number of iterations
    int count = 0;

    // Declare and initialize a pointer variable to point to the beginning of the pattern array
    char* p = pattern;

    // Declare and initialize a string variable to hold the current pattern being printed
    char current_pattern[strlen(pattern) + 1];

    // Declare and initialize an integer variable to keep track of the current position in the pattern array
    int pos = 0;

    // Declare and initialize an integer variable to keep track of the number of rows printed
    int rows = 0;

    // Print the first row
    printf(" ");
    for (int i = 0; i < strlen(pattern); i++) {
        printf("%c", *p);
        current_pattern[i] = *p;
    }
    printf("%s", current_pattern);

    // Loop through the pattern array to print subsequent rows
    while (rows < 10) {
        // Print a space between rows
        printf(" ");

        // Print the current row
        printf("%s", current_pattern);

        // Increment the current position in the pattern array
        pos++;

        // If the current position is at the end of the pattern array, reset it to the beginning
        if (pos == strlen(pattern)) {
            pos = 0;
        }

        // Print the rest of the current row
        for (int i = strlen(pattern); i < 10; i++) {
            printf("%c", *p);
        }

        // Update the current pattern to be the rest of the current row
        for (int i = strlen(pattern); i < 10; i++) {
            current_pattern[i] = *p;
        }

        // Increment the number of rows printed
        rows++;
    }

    // Print a newline character to move to the next line
    printf("\n");

    return 0;
}