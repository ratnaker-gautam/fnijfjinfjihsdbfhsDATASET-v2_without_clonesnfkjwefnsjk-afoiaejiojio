//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isWordChar(char c) {
    return isalnum(c) || c == '\'';
}

void extractWords(const char *input, WordFrequency *wordFrequencies, int *wordCount) {
    char *token;
    char *inputCopy = strdup(input);
    token = strtok(inputCopy, " ,.!?;:\n");
    
    while (token != NULL) {
        toLowerCase(token);
        if (strlen(token) > 0) {
            int found = 0;
            for (int i = 0; i < *wordCount; i++) {
                if (strcmp(wordFrequencies[i].word, token) == 0) {
                    wordFrequencies[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found && *wordCount < MAX_WORDS) {
                strcpy(wordFrequencies[*wordCount].word, token);
                wordFrequencies[*wordCount].count = 1;
                (*wordCount)++;
            }
        }
        token = strtok(NULL, " ,.!?;:\n");
    }
    free(inputCopy);
}

void printWordFrequencies(WordFrequency *wordFrequencies, int wordCount) {
    printf("\nWord Frequencies:\n");
    printf("------------------\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }
}

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;
    return wordB->count - wordA->count; // Sort in descending order
}

void sortFrequencies(WordFrequency *wordFrequencies, int wordCount) {
    qsort(wordFrequencies, wordCount, sizeof(WordFrequency), compareWords);
}

int main() {
    char input[10000];
    WordFrequency wordFrequencies[MAX_WORDS];
    int wordCount = 0;

    printf("Enter text (press Ctrl+D to end input):\n");

    // Read multiline input until EOF
    while (fgets(input, sizeof(input), stdin) != NULL) {
        extractWords(input, wordFrequencies, &wordCount);
    }

    sortFrequencies(wordFrequencies, wordCount);
    printWordFrequencies(wordFrequencies, wordCount);

    return 0;
}