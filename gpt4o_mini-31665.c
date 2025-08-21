//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define INITIAL_BUFFER_SIZE 512

// Function prototypes
void countWords(const char *text, int *wordCount, int *lineCount, int *charCount);
char* readInput();
void displayCounts(int words, int lines, int chars);

int main() {
    printf("Welcome to the C Word Count Tool!\n");
    printf("Please enter text (end input with Ctrl+D):\n");

    char *inputText = readInput();
    if (inputText == NULL) {
        printf("Error reading input.\n");
        return 1;
    }

    int wordCount = 0, lineCount = 0, charCount = 0;
    countWords(inputText, &wordCount, &lineCount, &charCount);
    
    displayCounts(wordCount, lineCount, charCount);

    free(inputText);
    return 0;
}

char* readInput() {
    size_t bufferSize = INITIAL_BUFFER_SIZE;
    size_t inputLength = 0;
    char *buffer = malloc(bufferSize);
    if (buffer == NULL) {
        return NULL; // Memory allocation failed
    }

    int c;
    while ((c = getchar()) != EOF) {
        // Expanding buffer if needed
        if (inputLength >= bufferSize - 1) {
            bufferSize *= 2;
            char *temp = realloc(buffer, bufferSize);
            if (temp == NULL) {
                free(buffer);
                return NULL; // Memory allocation failed
            }
            buffer = temp;
        }
        buffer[inputLength++] = (char)c;
    }
    buffer[inputLength] = '\0'; // Null-terminate the string
    return buffer;
}

void countWords(const char *text, int *wordCount, int *lineCount, int *charCount) {
    int inWord = 0; // State variable for word detection
    
    for (const char *ptr = text; *ptr; ptr++) {
        (*charCount)++;
        
        if (*ptr == '\n') {
            (*lineCount)++;
        }
        
        if (isspace(*ptr)) {
            inWord = 0; // Not in a word anymore
        } else if (!inWord) {
            inWord = 1; // Found the start of a new word
            (*wordCount)++;
        }
    }

    // Handle the case where input ends without a newline
    if (text[0] != '\0') {
        (*lineCount)++; // Count the last line
    }
}

void displayCounts(int words, int lines, int chars) {
    printf("\n--- Word Count Results ---\n");
    printf("Total Words: %d\n", words);
    printf("Total Lines: %d\n", lines);
    printf("Total Characters: %d\n", chars);
    printf("--------------------------\n");
}