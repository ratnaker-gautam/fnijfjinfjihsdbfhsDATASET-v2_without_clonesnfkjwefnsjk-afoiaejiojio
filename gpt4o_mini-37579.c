//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Structure to hold the metadata
typedef struct {
    int line_count;
    int word_count;
    int char_count;
} Metadata;

// Function to count words in a line
int count_words(const char *line) {
    int count = 0;
    int in_word = 0;
    for (const char *ptr = line; *ptr; ptr++) {
        if (isspace((unsigned char)*ptr)) {
            if (in_word) {
                count++;
                in_word = 0;
            }
        } else {
            in_word = 1;
        }
    }
    if (in_word) {
        count++;
    }
    return count;
}

// Function to extract metadata from a file
Metadata extract_metadata(const char *filename) {
    FILE *file = fopen(filename, "r");
    Metadata metadata = {0, 0, 0};
    char line[MAX_LINE_LENGTH];

    if (!file) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), file)) {
        metadata.line_count++;
        metadata.char_count += strlen(line);
        metadata.word_count += count_words(line);
    }

    fclose(file);
    return metadata;
}

// Function to display the metadata
void display_metadata(const Metadata *metadata, const char *filename) {
    printf("Metadata for file: %s\n", filename);
    printf("--------------------------------------------------\n");
    printf("Line Count:   %d\n", metadata->line_count);
    printf("Word Count:   %d\n", metadata->word_count);
    printf("Character Count: %d\n", metadata->char_count);
    printf("--------------------------------------------------\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Metadata metadata = extract_metadata(argv[1]);
    display_metadata(&metadata, argv[1]);

    return EXIT_SUCCESS;
}