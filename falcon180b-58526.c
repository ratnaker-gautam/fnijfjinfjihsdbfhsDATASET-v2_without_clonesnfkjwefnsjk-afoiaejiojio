//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function to extract metadata from a file
void extract_metadata(FILE *file, char *filename) {
    char line[MAX_LINE_LENGTH];
    int num_lines = 0;
    int num_words = 0;
    int num_chars = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        num_lines++;
        num_words += count_words(line);
        num_chars += strlen(line);
    }

    printf("Filename: %s\n", filename);
    printf("Number of lines: %d\n", num_lines);
    printf("Number of words: %d\n", num_words);
    printf("Number of characters: %d\n", num_chars);
}

// Function to count the number of words in a line
int count_words(char *line) {
    int num_words = 0;
    char *word = strtok(line, " ");

    while (word!= NULL) {
        num_words++;
        word = strtok(NULL, " ");
    }

    return num_words;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    extract_metadata(file, argv[1]);

    fclose(file);
    return 0;
}