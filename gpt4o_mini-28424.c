//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define BUFFER_SIZE 1024

void countWordsLinesChars(FILE *file, long *wordCount, long *lineCount, long *charCount) {
    char buffer[BUFFER_SIZE];
    int inWord = 0;

    while (fgets(buffer, BUFFER_SIZE, file) != NULL) {
        (*lineCount)++; // Increment line count for each line read
        *charCount += strlen(buffer); // Update character count

        for (int i = 0; buffer[i] != '\0'; i++) {
            if (isspace(buffer[i])) {
                if (inWord) {
                    inWord = 0; // End of a word
                }
            } else {
                if (!inWord) {
                    inWord = 1; // Start of a new word
                    (*wordCount)++; // Increment word count
                }
            }
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    long wordCount = 0, lineCount = 0, charCount = 0;

    if (argc < 2) {
        // No file name provided - read from standard input
        printf("Reading from standard input. Press Ctrl+D to finish input.\n");
        countWordsLinesChars(stdin, &wordCount, &lineCount, &charCount);
    } else {
        // Open the specified file
        file = fopen(argv[1], "r");
        if (file == NULL) {
            perror("Error opening file");
            return EXIT_FAILURE;
        }
        countWordsLinesChars(file, &wordCount, &lineCount, &charCount);
        fclose(file); // Close the file after reading
    }

    // Output the results
    printf("Total lines: %ld\n", lineCount);
    printf("Total words: %ld\n", wordCount);
    printf("Total characters: %ld\n", charCount);

    return EXIT_SUCCESS;
}