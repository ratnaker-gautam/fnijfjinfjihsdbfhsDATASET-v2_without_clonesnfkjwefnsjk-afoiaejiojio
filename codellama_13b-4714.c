//Code Llama-13B DATASET v1.0 Category: Word Count Tool ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32

int main(int argc, char *argv[]) {
    // Check for correct number of arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Open the file and check for errors
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", argv[1]);
        return 1;
    }

    // Initialize variables
    char line[MAX_LINE_LENGTH];
    char *word = NULL;
    int word_count = 0;
    int char_count = 0;
    int line_count = 0;

    // Read each line of the file
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        // Increment line count
        line_count++;

        // Tokenize the line
        word = strtok(line, " ");

        // Loop through each word in the line
        while (word != NULL) {
            // Increment word count
            word_count++;

            // Increment character count
            char_count += strlen(word);

            // Get the next word
            word = strtok(NULL, " ");
        }
    }

    // Print the results
    printf("Line count: %d\n", line_count);
    printf("Word count: %d\n", word_count);
    printf("Character count: %d\n", char_count);

    // Close the file
    fclose(file);

    return 0;
}