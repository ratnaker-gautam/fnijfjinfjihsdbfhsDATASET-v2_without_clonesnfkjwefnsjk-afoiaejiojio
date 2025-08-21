//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function to extract metadata from a file
void extract_metadata(FILE *file) {
    char line[MAX_LINE_LENGTH];
    int num_lines = 0;
    int num_words = 0;
    int num_characters = 0;
    int longest_line = 0;
    int shortest_line = MAX_LINE_LENGTH;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        num_lines++;
        int length = strlen(line);
        if (length > 0) {
            num_characters += length;
            int num_words_in_line = 1;
            char *word = strtok(line, " ");
            while (word!= NULL) {
                num_words++;
                num_words_in_line++;
                word = strtok(NULL, " ");
            }
            if (num_words_in_line > longest_line) {
                longest_line = num_words_in_line;
            }
            if (num_words_in_line < shortest_line) {
                shortest_line = num_words_in_line;
            }
        }
    }

    printf("Number of lines: %d\n", num_lines);
    printf("Number of words: %d\n", num_words);
    printf("Number of characters: %d\n", num_characters);
    printf("Longest line: %d words\n", longest_line);
    printf("Shortest line: %d words\n", shortest_line);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file '%s'\n", argv[1]);
        exit(1);
    }

    extract_metadata(file);

    fclose(file);
    return 0;
}