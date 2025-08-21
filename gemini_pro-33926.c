//GEMINI-pro DATASET v1.0 Category: File handling ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

// Function to count the number of words in a file
int countWords(FILE *fp) {
    int count = 0;
    char ch;

    // Read the file character by character
    while((ch = fgetc(fp)) != EOF) {
        // If the character is a space, increment the word count
        if(ch == ' ') {
            count++;
        }
    }

    // Return the word count
    return count;
}

// Function to count the number of lines in a file
int countLines(FILE *fp) {
    int count = 0;
    char ch;

    // Read the file character by character
    while((ch = fgetc(fp)) != EOF) {
        // If the character is a newline, increment the line count
        if(ch == '\n') {
            count++;
        }
    }

    // Return the line count
    return count;
}

// Function to count the number of characters in a file
int countCharacters(FILE *fp) {
    int count = 0;
    char ch;

    // Read the file character by character
    while((ch = fgetc(fp)) != EOF) {
        // Increment the character count
        count++;
    }

    // Return the character count
    return count;
}

// Main function
int main() {
    // Open the file
    FILE *fp = fopen("file.txt", "r");

    // If the file could not be opened, print an error message and exit
    if(fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Count the number of words, lines, and characters in the file
    int words = countWords(fp);
    int lines = countLines(fp);
    int characters = countCharacters(fp);

    // Print the results
    printf("The file contains %d words, %d lines, and %d characters.\n", words, lines, characters);

    // Close the file
    fclose(fp);

    return EXIT_SUCCESS;
}