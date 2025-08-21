//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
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

int isWordCharacter(char c) {
    return isalnum(c) || c == '\''; // Allow alphanumeric and apostrophes
}

void addWord(WordFrequency *wordList, int *currentIndex, const char *word) {
    for (int i = 0; i < *currentIndex; i++) {
        if (strcmp(wordList[i].word, word) == 0) {
            wordList[i].count++;
            return;
        }
    }

    // Add new word
    strcpy(wordList[*currentIndex].word, word);
    wordList[*currentIndex].count = 1;
    (*currentIndex)++;
}

void printWordFrequencies(WordFrequency *wordList, int totalWords) {
    printf("\nWord Frequencies:\n");
    printf("==================\n");
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].count);
    }
}

void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s for reading.\n", filename);
        return;
    }

    WordFrequency wordList[MAX_WORDS];
    int currentIndex = 0;

    char word[MAX_WORD_LENGTH];
    int position = 0;

    int ch;
    while ((ch = fgetc(file)) != EOF) {
        if (isWordCharacter(ch)) {
            word[position++] = ch;
        } else {
            if (position > 0) {
                word[position] = '\0'; // Null-terminate the word
                toLowerCase(word); // Convert to lowercase for consistency
                addWord(wordList, &currentIndex, word); // Add to the list
                position = 0; // Reset for the next word
            }
        }
    }
    
    // To capture the last word if the file doesn't end with a separator
    if (position > 0) {
        word[position] = '\0';
        toLowerCase(word);
        addWord(wordList, &currentIndex, word);
    }

    fclose(file);

    printWordFrequencies(wordList, currentIndex);
}

int main(int argc, char *argv[]) {
    printf("Welcome to the Enthusiastic Word Frequency Counter!\n");
    printf("===================================================\n");

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    processFile(argv[1]);

    printf("\nThank you for using the Word Frequency Counter!\n");
    printf("===================================================\n");

    return 0;
}