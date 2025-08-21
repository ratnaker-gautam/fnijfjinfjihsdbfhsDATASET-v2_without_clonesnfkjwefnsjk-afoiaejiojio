//Falcon2-11B DATASET v1.0 Category: Word Frequency Counter ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to count the frequency of words
int countWords(FILE* filePtr, int* wordCount) {
    // Declare a pointer to store each word
    char* word = malloc(sizeof(char));

    // Read each line of the file
    while (fgets(word, sizeof(char), filePtr)) {
        // Ignore empty lines
        if (*word == '\n')
            continue;

        // Split the line into words
        char* nextWord = strtok(word, " ");

        // Count the frequency of each word
        while (nextWord!= NULL) {
            (*wordCount)++;
            nextWord = strtok(NULL, " ");
        }
    }

    // Free the allocated memory
    free(word);

    return 0;
}

int main() {
    int wordCount = 0; // Initialize word count to zero

    // Open the wordlist.txt file for reading
    FILE* filePtr = fopen("wordlist.txt", "r");
    if (filePtr == NULL) {
        fprintf(stderr, "Error opening file\n");
        exit(1);
    }

    // Call the function to count the frequency of words
    countWords(filePtr, &wordCount);

    // Print the word count
    printf("Total number of words: %d\n", wordCount);

    // Close the file
    fclose(filePtr);

    return 0;
}