//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LENGTH 256
#define DELIMITER " \t\n"

// Struct to hold lines and their respective lengths
typedef struct {
    char *lines[MAX_LINES];
    int lengths[MAX_LINES];
    int count;
} TextProcessor;

// Function prototypes
void initTextProcessor(TextProcessor *tp);
void loadFile(TextProcessor *tp, const char *filename);
void printLines(TextProcessor *tp);
void findWord(TextProcessor *tp, const char *word);
void freeTextProcessor(TextProcessor *tp);

int main(int argc, char *argv[]) {
    TextProcessor tp;
    initTextProcessor(&tp);

    // Check for valid arguments
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <file> <word>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Load the specified file
    loadFile(&tp, argv[1]);

    // Output the loaded lines
    printf("Loaded lines:\n");
    printLines(&tp);

    // Find occurrences of the specified word
    findWord(&tp, argv[2]);

    // Free allocated memory
    freeTextProcessor(&tp);
    return EXIT_SUCCESS;
}

// Initialize the TextProcessor struct
void initTextProcessor(TextProcessor *tp) {
    tp->count = 0;
    for (int i = 0; i < MAX_LINES; i++) {
        tp->lines[i] = NULL;
        tp->lengths[i] = 0;
    }
}

// Load lines from a file into the TextProcessor
void loadFile(TextProcessor *tp, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char buffer[MAX_LENGTH];
    while (tp->count < MAX_LINES && fgets(buffer, sizeof(buffer), file)) {
        tp->lines[tp->count] = strdup(buffer);
        tp->lengths[tp->count] = strlen(buffer);
        tp->count++;
    }

    fclose(file);
}

// Print all lines stored in the TextProcessor
void printLines(TextProcessor *tp) {
    for (int i = 0; i < tp->count; i++) {
        printf("%d: %s", i + 1, tp->lines[i]);
    }
}

// Find and print occurrences of a word in the lines
void findWord(TextProcessor *tp, const char *word) {
    int found = 0;
    for (int i = 0; i < tp->count; i++) {
        char *line = tp->lines[i];
        char *token = strtok(line, DELIMITER);
        while (token != NULL) {
            if (strcmp(token, word) == 0) {
                printf("Found '%s' in line %d: %s", word, i + 1, tp->lines[i]);
                found = 1;
                break;
            }
            token = strtok(NULL, DELIMITER);
        }
    }
    if (!found) {
        printf("No occurrences of '%s' found.\n", word);
    }
}

// Free allocated memory for the TextProcessor
void freeTextProcessor(TextProcessor *tp) {
    for (int i = 0; i < tp->count; i++) {
        free(tp->lines[i]);
        tp->lines[i] = NULL;
    }
}