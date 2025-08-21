//Code Llama-13B DATASET v1.0 Category: Word Count Tool ; Style: complete
/*
 * C Word Count Tool Example Program
 *
 * This program takes a file as input and counts the number of words in it.
 */

#include <stdio.h>
#include <string.h>

int main(int argc, char **argv) {
    // Check if the file name is provided
    if (argc != 2) {
        printf("Usage: %s <file_name>\n", argv[0]);
        return 1;
    }

    // Open the file
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Failed to open file: %s\n", argv[1]);
        return 2;
    }

    // Initialize the word count
    int word_count = 0;

    // Read the file and count the words
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        // Ignore the newline character at the end of the line
        line[strcspn(line, "\n")] = 0;

        // Split the line into words
        char *word = strtok(line, " ");
        while (word != NULL) {
            // Increment the word count
            word_count++;

            // Get the next word
            word = strtok(NULL, " ");
        }
    }

    // Print the word count
    printf("Word Count: %d\n", word_count);

    // Close the file
    fclose(file);

    return 0;
}