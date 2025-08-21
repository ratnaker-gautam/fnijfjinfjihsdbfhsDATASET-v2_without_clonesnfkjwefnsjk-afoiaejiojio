//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LENGTH 256

// Function to read the contents of a file into an array of strings
int read_file(const char* filename, char lines[MAX_LINES][MAX_LENGTH]) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s\n", filename);
        return -1;
    }

    int line_count = 0;
    while (line_count < MAX_LINES && fgets(lines[line_count], MAX_LENGTH, file) != NULL) {
        line_count++;
    }

    fclose(file);
    return line_count;
}

// Function to summarize the content by extracting key sentences
void summarize_content(char lines[MAX_LINES][MAX_LENGTH], int line_count) {
    printf("Summary of the content:\n\n");
    for (int i = 0; i < line_count; i++) {
        if (strstr(lines[i], "important") != NULL || 
            strstr(lines[i], "key") != NULL ||
            strstr(lines[i], "summary") != NULL) {
            printf("%s", lines[i]);
        }
    }
    printf("\nEnd of summary.\n");
}

// Main function
int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char lines[MAX_LINES][MAX_LENGTH];
    int line_count = read_file(argv[1], lines);

    if (line_count == -1) {
        return 1;
    }

    summarize_content(lines, line_count);
    return 0;
}