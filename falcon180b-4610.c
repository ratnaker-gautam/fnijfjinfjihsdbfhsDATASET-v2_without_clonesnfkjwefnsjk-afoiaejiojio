//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32

// Function to count the number of words in a line
int count_words(char* line) {
    int count = 0;
    char* word = strtok(line, " \t\n\r\f\v");

    while (word!= NULL) {
        if (strlen(word) <= MAX_WORD_LENGTH) {
            count++;
        }
        word = strtok(NULL, " \t\n\r\f\v");
    }

    return count;
}

// Function to count the number of lines in a file
int count_lines(FILE* file) {
    int count = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        count++;
    }

    return count;
}

// Function to count the number of words in a file
int count_words_in_file(FILE* file) {
    int count = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        count += count_words(line);
    }

    return count;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    int num_lines = count_lines(file);
    int num_words = count_words_in_file(file);

    printf("Number of lines: %d\n", num_lines);
    printf("Number of words: %d\n", num_words);

    fclose(file);
    return 0;
}