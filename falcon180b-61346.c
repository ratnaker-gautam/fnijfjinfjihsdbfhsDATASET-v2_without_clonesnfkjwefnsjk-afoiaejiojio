//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEYWORDS 10

typedef struct {
    char *keyword;
    int count;
} Keyword;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    char *keywords[MAX_KEYWORDS];
    int numKeywords = 0;
    Keyword keywordResults[MAX_KEYWORDS];

    // Initialize all keyword counts to zero
    for (int i = 0; i < MAX_KEYWORDS; i++) {
        keywordResults[i].count = 0;
    }

    // Read in the file
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        // Remove newline character from the end of the line
        line[strcspn(line, "\n")] = '\0';

        // Convert line to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Split line into words
        char *word = strtok(line, " ");
        while (word!= NULL) {
            // Check if word is a keyword
            for (int i = 0; i < numKeywords; i++) {
                if (strcmp(word, keywords[i]) == 0) {
                    keywordResults[i].count++;
                    break;
                }
            }

            // If word is not a keyword, add it to the list of keywords
            if (numKeywords < MAX_KEYWORDS) {
                keywords[numKeywords] = strdup(word);
                numKeywords++;
            }

            word = strtok(NULL, " ");
        }
    }

    // Print keyword results
    printf("Keyword Counts:\n");
    for (int i = 0; i < numKeywords; i++) {
        printf("%s: %d\n", keywords[i], keywordResults[i].count);
    }

    // Free memory
    for (int i = 0; i < numKeywords; i++) {
        free(keywords[i]);
    }

    fclose(file);
    return 0;
}