//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORDS 1000

// Structure to hold the word count for each unique word
typedef struct {
    char word[MAX_LINE_LENGTH];
    int count;
} WordCount;

// Function prototypes
void toLowerCase(char *str);
void processFile(const char *filename);
void cleanWord(char *word);
void sortWords(WordCount *words, int wordCount);
void printWordCount(WordCount *words, int wordCount);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    processFile(argv[1]);
    return 0;
}

void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        return;
    }

    WordCount words[MAX_WORDS] = {0};
    int wordCount = 0;
    char line[MAX_LINE_LENGTH];

    // Read each line from the file
    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \n\t,;:.!?'\"()[]{}");
        while (token != NULL) {
            char cleanedWord[MAX_LINE_LENGTH];
            strcpy(cleanedWord, token);
            cleanWord(cleanedWord);
            toLowerCase(cleanedWord);

            // Check if the word is already counted
            int found = 0;
            for (int i = 0; i < wordCount; i++) {
                if (strcmp(words[i].word, cleanedWord) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }

            // If not found, add it to the array
            if (!found && wordCount < MAX_WORDS) {
                strcpy(words[wordCount].word, cleanedWord);
                words[wordCount].count = 1;
                wordCount++;
            }

            token = strtok(NULL, " \n\t,;:.!?'\"()[]{}");
        }
    }

    fclose(file);
    sortWords(words, wordCount);
    printWordCount(words, wordCount);
}

void cleanWord(char *word) {
    // Remove unwanted characters and whitespace
    int n = strlen(word);
    for (int i = 0; i < n; i++) {
        if (!isalnum(word[i])) {
            word[i] = '\0'; // Replace non-alphanumeric with null terminator
            break;
        }
    }
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void sortWords(WordCount *words, int wordCount) {
    // Simple insertion sort for the words based on count
    for (int i = 1; i < wordCount; i++) {
        WordCount key = words[i];
        int j = i - 1;
        while (j >= 0 && words[j].count < key.count) {
            words[j + 1] = words[j];
            j--;
        }
        words[j + 1] = key;
    }
}

void printWordCount(WordCount *words, int wordCount) {
    printf("Word Counts (sorted by frequency):\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}