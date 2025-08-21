//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

// Function to count number of words in a line
int count_words(char *line) {
    int count = 0;
    char *word = strtok(line, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to count number of lines in a file
int count_lines(FILE *file) {
    int count = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        count++;
    }
    return count;
}

// Function to count number of characters in a line, excluding whitespace
int count_chars(char *line) {
    int count = 0;
    while (*line!= '\0') {
        if (!isspace(*line)) {
            count++;
        }
        line++;
    }
    return count;
}

// Function to print word count, line count, and character count
void print_counts(int word_count, int line_count, int char_count) {
    printf("Word count: %d\n", word_count);
    printf("Line count: %d\n", line_count);
    printf("Character count: %d\n", char_count);
}

// Main function
int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int word_count = 0, line_count = 0, char_count = 0;

    // Open file for reading
    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    // Read each line and count words, lines, and characters
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        word_count += count_words(line);
        line_count++;
        char_count += count_chars(line);
    }

    // Print counts
    print_counts(word_count, line_count, char_count);

    // Close file
    fclose(file);

    return 0;
}