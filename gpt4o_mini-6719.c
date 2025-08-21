//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1000
#define MAX_LINES 100
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

// Function prototypes
void readTextFile(const char *filename, char text[MAX_LINES][MAX], int *lineCount);
void summarizeText(char text[MAX_LINES][MAX], int lineCount);
void extractKeywords(char *line, char keywords[MAX_WORDS][MAX_WORD_LENGTH], int *keywordCount);
int isKeyword(char *word, char keywords[MAX_WORDS][MAX_WORD_LENGTH], int keywordCount);

int main() {
    char text[MAX_LINES][MAX];
    int lineCount = 0;

    const char *filename = "input.txt";
    readTextFile(filename, text, &lineCount);
    summarizeText(text, lineCount);

    return 0;
}

// Function to read text from a file and store it in a 2D array
void readTextFile(const char *filename, char text[MAX_LINES][MAX], int *lineCount) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    while (fgets(text[*lineCount], MAX, file) != NULL && *lineCount < MAX_LINES) {
        // Remove newline character
        text[*lineCount][strcspn(text[*lineCount], "\n")] = 0;
        (*lineCount)++;
    }
    fclose(file);
}

// Function to summarize the text by extracting keywords and printing the summary
void summarizeText(char text[MAX_LINES][MAX], int lineCount) {
    char keywords[MAX_WORDS][MAX_WORD_LENGTH];
    int keywordCount = 0;

    // Step 1: Extract keywords from each line
    for (int i = 0; i < lineCount; i++) {
        extractKeywords(text[i], keywords, &keywordCount);
    }

    // Step 2: Print the summary based on keywords
    printf("\n--- Summary ---\n");
    for (int i = 0; i < lineCount; i++) {
        // Print the line only if it contains any keywords
        for (int j = 0; j < keywordCount; j++) {
            if (isKeyword(keywords[j], text[i], keywordCount)) {
                printf("%s\n", text[i]);
                break;
            }
        }
    }
}

// Function to extract keywords from a line of text
void extractKeywords(char *line, char keywords[MAX_WORDS][MAX_WORD_LENGTH], int *keywordCount) {
    char *token = strtok(line, " ");
    while (token != NULL) {
        if (strlen(token) >= 3) { // Filtering short words
            strcpy(keywords[*keywordCount], token);
            (*keywordCount)++;
        }
        token = strtok(NULL, " ");
    }
}

// Function to check if a word is a keyword
int isKeyword(char *word, char keywords[MAX_WORDS][MAX_WORD_LENGTH], int keywordCount) {
    for (int i = 0; i < keywordCount; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1; // Found a keyword
        }
    }
    return 0; // Not a keyword
}