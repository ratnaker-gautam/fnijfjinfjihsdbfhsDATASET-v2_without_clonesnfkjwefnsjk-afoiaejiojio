//Code Llama-13B DATASET v1.0 Category: Log analysis ; Style: Romeo and Juliet
/*
* Program to analyze a log file of Romeo and Juliet
* and count the number of words, lines, and characters.
*/

#include <stdio.h>

int main() {
    // Variables to store the counts
    int word_count = 0, line_count = 0, char_count = 0;

    // Open the log file
    FILE *fp = fopen("romeo_and_juliet.log", "r");

    // Check if the file was opened successfully
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    // Read each line of the file
    char line[100];
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Increment the line count
        line_count++;

        // Get the length of the line
        int len = strlen(line);

        // Increment the character count
        char_count += len;

        // Split the line into words
        char *word = strtok(line, " ");

        // Increment the word count
        while (word != NULL) {
            word_count++;
            word = strtok(NULL, " ");
        }
    }

    // Close the file
    fclose(fp);

    // Print the counts
    printf("Word count: %d\n", word_count);
    printf("Line count: %d\n", line_count);
    printf("Character count: %d\n", char_count);

    return 0;
}