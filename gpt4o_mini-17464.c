//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

// Function Prototypes
void processLine(char *line);
void cleanWord(char *word);
int compareWords(const void *a, const void *b);
void uniqueWords(char words[MAX_WORDS][MAX_WORD_LENGTH], int count);
void displayWordFrequency(char words[MAX_WORDS][MAX_WORD_LENGTH], int count);

int main() {
    char line[MAX_LINE_LENGTH];
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int wordCount = 0;

    printf("Welcome to the Text Analysis Program!\n");
    printf("Please enter your text (type 'exit' to finish):\n");

    while (1) {
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break; // End of file or an error
        }

        // Exit condition
        if (strcmp(line, "exit\n") == 0) {
            break;
        }

        // Process the line to extract words
        processLine(line);
        // Store words in an array
        char *token = strtok(line, " \t\n");
        while (token != NULL && wordCount < MAX_WORDS) {
            cleanWord(token);
            strcpy(words[wordCount++], token);
            token = strtok(NULL, " \t\n");
        }
    }

    // Sort the words
    qsort(words, wordCount, sizeof(words[0]), compareWords);
    
    // Display unique words and their frequency
    uniqueWords(words, wordCount);
    
    return 0;
}

// Function to process a line and count words
void processLine(char *line) {
    // Process text for further analysis
    // For this example, we just pass it directly
}

// Function to clean up a word (removing punctuations and converting to lower case)
void cleanWord(char *word) {
    char cleanedWord[MAX_WORD_LENGTH];
    int j = 0;

    for (int i = 0; word[i]; i++) {
        if (isalpha(word[i]) || isdigit(word[i])) {
            cleanedWord[j++] = tolower(word[i]);
        }
    }
    cleanedWord[j] = '\0'; // Null-terminate cleaned word
    strcpy(word, cleanedWord);
}

// Function to compare two words (for qsort)
int compareWords(const void *a, const void *b) {
    return strcmp(*(const char **)a, *(const char **)b);
}

// Function to display unique words and their frequencies
void uniqueWords(char words[MAX_WORDS][MAX_WORD_LENGTH], int count) {
    int frequency[MAX_WORDS] = {0};
    char uniqueWords[MAX_WORDS][MAX_WORD_LENGTH];
    int uniqueCount = 0;

    for (int i = 0; i < count; i++) {
        if (i == 0 || strcmp(words[i], words[i - 1]) != 0) {
            strcpy(uniqueWords[uniqueCount], words[i]);
            frequency[uniqueCount] = 1;
            uniqueCount++;
        } else {
            frequency[uniqueCount - 1]++;
        }
    }

    printf("\nUnique Words and their Frequencies:\n");
    for (int i = 0; i < uniqueCount; i++) {
        printf("%s: %d times\n", uniqueWords[i], frequency[i]);
    }
}

// Additional functions can be added for more analyses as needed