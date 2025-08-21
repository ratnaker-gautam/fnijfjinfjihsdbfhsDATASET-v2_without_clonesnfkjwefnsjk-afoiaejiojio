//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50
#define MAX_LINE_LENGTH 255

// Structure to hold word frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

// Function to compare two WordFrequency structures
int compare(const void *a, const void *b) {
    return strcmp(((WordFrequency *)a)->word, ((WordFrequency *)b)->word);
}

// Function to convert a word to lowercase
void toLowerCase(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower(word[i]);
    }
}

// Function to read a file and get statistics
void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Could not open file %s\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    WordFrequency words[MAX_WORDS] = {0};
    int wordCount = 0;
    int lineCount = 0;
    int charCount = 0;

    while (fgets(line, sizeof(line), file)) {
        lineCount++;
        charCount += strlen(line);

        char *token = strtok(line, " \n");
        while (token) {
            toLowerCase(token);
            int found = 0;

            // Check if the word is already in the list
            for (int i = 0; i < wordCount; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }

            // If not found, add it to the list
            if (!found && wordCount < MAX_WORDS) {
                strcpy(words[wordCount].word, token);
                words[wordCount].count = 1;
                wordCount++;
            }

            token = strtok(NULL, " \n");
        }
    }

    fclose(file);

    // Display statistics
    printf("File Statistics:\n");
    printf("Lines: %d\n", lineCount);
    printf("Characters: %d\n", charCount);
    printf("Words: %d\n", wordCount);

    // Sort words alphabetically
    qsort(words, wordCount, sizeof(WordFrequency), compare);

    // Display word frequencies
    printf("\nWord Frequencies:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    processFile(argv[1]);
    return 0;
}