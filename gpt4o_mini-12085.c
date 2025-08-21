//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to count lines, words, and characters in the file
void extractMetadata(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open file");
        return;
    }

    char line[1024];
    int totalLines = 0;
    int totalWords = 0;
    int totalChars = 0;

    while (fgets(line, sizeof(line), file)) {
        totalLines++;
        totalChars += strlen(line);

        // Tokenize the line to count words
        char *token = strtok(line, " \t\n");
        while (token != NULL) {
            totalWords++;
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(file);

    printf("Metadata for file: %s\n", filename);
    printf("-----------------------------------\n");
    printf("Total Lines: %d\n", totalLines);
    printf("Total Words: %d\n", totalWords);
    printf("Total Characters: %d\n", totalChars);
    printf("-----------------------------------\n");
}

// Main function
int main(int argc, char *argv[]) {
    printf("Welcome to the C Metadata Extractor!\n");
    printf("Let’s analyze some text files!\n");

    if (argc < 2) {
        printf("Usage: %s <file1> <file2> ... <fileN>\n", argv[0]);
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        printf("Processing file: %s...\n", argv[i]);
        extractMetadata(argv[i]);
    }

    printf("Metadata extraction completed! 🎉\n");
    return 0;
}