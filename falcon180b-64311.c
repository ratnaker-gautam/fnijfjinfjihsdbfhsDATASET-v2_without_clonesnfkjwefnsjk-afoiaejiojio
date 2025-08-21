//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

// Function to extract metadata from a file
void extract_metadata(FILE *file, char *filename) {
    char line[MAX_LINE_LENGTH];
    int line_num = 0;

    // Extract file size
    rewind(file);
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    // Extract line count
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line_num++;
    }

    // Extract word count
    char *word = strtok(line, " ");
    int word_count = 0;
    while (word!= NULL) {
        word_count++;
        word = strtok(NULL, " ");
    }

    // Extract character count
    char *char_count_str = malloc(10 * sizeof(char));
    sprintf(char_count_str, "%d", strlen(line));
    int char_count = atoi(char_count_str);

    printf("File name: %s\n", filename);
    printf("File size: %ld bytes\n", file_size);
    printf("Line count: %d\n", line_num);
    printf("Word count: %d\n", word_count);
    printf("Character count: %d\n", char_count);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        exit(1);
    }

    extract_metadata(file, argv[1]);

    fclose(file);
    return 0;
}