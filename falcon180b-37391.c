//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: beginner-friendly
// C Word Count Tool Example Program

#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

int count_words(char *line);

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int line_count = 0;
    int word_count = 0;

    // Open the file for reading
    file = fopen("input.txt", "r");

    // Check if the file was opened successfully
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    // Loop through the file line by line
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line_count++;

        // Count the number of words in the current line
        int words_in_line = count_words(line);

        // Add the total number of words in the line to the word count
        word_count += words_in_line;
    }

    // Close the input file
    fclose(file);

    // Print the results
    printf("Total number of lines: %d\n", line_count);
    printf("Total number of words: %d\n", word_count);

    return 0;
}

// Function to count the number of words in a line
int count_words(char *line) {
    int word_count = 0;
    int in_word = 0;

    // Loop through the line character by character
    for (int i = 0; i < strlen(line); i++) {
        // Check if the current character is a space
        if (isspace(line[i])) {
            // If we were in a word, we have reached the end of it
            if (in_word) {
                word_count++;
                in_word = 0;
            }
        } else {
            // If we were not in a word, we have started a new one
            in_word = 1;
        }
    }

    // If we were in a word at the end of the line, count it
    if (in_word) {
        word_count++;
    }

    return word_count;
}

// End of program