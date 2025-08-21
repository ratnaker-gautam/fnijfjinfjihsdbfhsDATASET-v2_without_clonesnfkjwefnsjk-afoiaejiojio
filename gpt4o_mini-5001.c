//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: complex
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

int isWordCharacter(char ch) {
    return isalnum(ch) || ch == '\'';
}

void processWord(char *word, WordFrequency *wordFrequencies, int *uniqueWordCount) {
    int found = 0;
    for (int i = 0; i < *uniqueWordCount; i++) {
        if (strcmp(wordFrequencies[i].word, word) == 0) {
            wordFrequencies[i].count++;
            found = 1;
            break;
        }
    }
    if (!found) {
        strcpy(wordFrequencies[*uniqueWordCount].word, word);
        wordFrequencies[*uniqueWordCount].count = 1;
        (*uniqueWordCount)++;
    }
}

void readAndCountWords(FILE *file, WordFrequency *wordFrequencies, int *uniqueWordCount) {
    char ch;
    char word[MAX_WORD_LENGTH];
    int wordIndex = 0;

    while ((ch = fgetc(file)) != EOF) {
        if (isWordCharacter(ch)) {
            word[wordIndex++] = ch;
        } else {
            if (wordIndex > 0) {
                word[wordIndex] = '\0';
                toLowerCase(word);
                processWord(word, wordFrequencies, uniqueWordCount);
                wordIndex = 0;
            }
        }
    }
    
    // Process the last word if exists
    if (wordIndex > 0) {
        word[wordIndex] = '\0';
        toLowerCase(word);
        processWord(word, wordFrequencies, uniqueWordCount);
    }
}

void sortWordFrequencies(WordFrequency *wordFrequencies, int uniqueWordCount) {
    for (int i = 0; i < uniqueWordCount - 1; i++) {
        for (int j = 0; j < uniqueWordCount - i - 1; j++) {
            if (wordFrequencies[j].count < wordFrequencies[j + 1].count) {
                WordFrequency temp = wordFrequencies[j];
                wordFrequencies[j] = wordFrequencies[j + 1];
                wordFrequencies[j + 1] = temp;
            }
        }
    }
}

void printWordFrequencies(WordFrequency *wordFrequencies, int uniqueWordCount) {
    printf("Word Frequency Count:\n");
    for (int i = 0; i < uniqueWordCount; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    WordFrequency wordFrequencies[MAX_WORDS];
    int uniqueWordCount = 0;

    readAndCountWords(file, wordFrequencies, &uniqueWordCount);

    fclose(file);

    sortWordFrequencies(wordFrequencies, uniqueWordCount);
    printWordFrequencies(wordFrequencies, uniqueWordCount);

    return EXIT_SUCCESS;
}