//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

// Function to print ASCII art
void print_ascii_art(char *filename) {
    FILE *fp;
    char ch;
    int count = 0;

    // Open the file
    fp = fopen(filename, "r");

    // Check if file exists
    if (fp == NULL) {
        printf("Error: File does not exist.\n");
        exit(1);
    }

    // Loop through each character in the file
    while ((ch = fgetc(fp))!= EOF) {
        // Check if character is a letter
        if (isalpha(ch)) {
            // Convert character to uppercase
            ch = toupper(ch);

            // Check if character is a vowel
            if (ch == 'A' || ch == 'E' || ch == 'I' || ch == 'O' || ch == 'U') {
                // Print ASCII art for vowels
                printf("*\n");
            } else {
                // Print ASCII art for consonants
                printf("#\n");
            }
        } else {
            // Print space for non-letter characters
            printf(" \n");
        }

        // Increment character count
        count++;

        // Check if line is too long
        if (count > 80) {
            // Print newline character and reset count
            printf("\n");
            count = 0;
        }
    }

    // Close the file
    fclose(fp);
}

int main(int argc, char *argv[]) {
    // Check if correct number of arguments are provided
    if (argc!= 2) {
        printf("Usage:./program filename\n");
        exit(1);
    }

    // Call function to print ASCII art
    print_ascii_art(argv[1]);

    return 0;
}