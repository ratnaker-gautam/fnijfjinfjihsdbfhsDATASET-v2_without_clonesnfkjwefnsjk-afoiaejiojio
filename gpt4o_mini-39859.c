//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORD_LENGTH 50
#define MAX_WORDS 100
#define MAX_LINES 100

typedef struct {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int count;
} WordList;

typedef struct {
    WordList wordList[MAX_LINES];
    int count;
} TextData;

void clearString(char *str) {
    memset(str, 0, MAX_LINE_LENGTH);
}

void extractWords(char *line, WordList *wordList) {
    char *token = strtok(line, " \n");
    while (token != NULL) {
        strcpy(wordList->words[wordList->count], token);
        wordList->count++;
        token = strtok(NULL, " \n");
    }
}

void loadTextData(const char *filename, TextData *textData) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    textData->count = 0;

    while (fgets(line, sizeof(line), file) && textData->count < MAX_LINES) {
        extractWords(line, &textData->wordList[textData->count]);
        textData->count++;
    }

    fclose(file);
}

void printWordFrequency(const TextData *textData) {
    printf("Word Frequency Count:\n");
    for (int i = 0; i < textData->count; i++) {
        for (int j = 0; j < textData->wordList[i].count; j++) {
            int frequency = 0;
            const char *wordToCount = textData->wordList[i].words[j];

            for (int k = 0; k < textData->count; k++) {
                for (int l = 0; l < textData->wordList[k].count; l++) {
                    if (strcmp(wordToCount, textData->wordList[k].words[l]) == 0) {
                        frequency++;
                    }
                }
            }

            printf("'%s': %d\n", wordToCount, frequency);
        }
    }
}

void findLongestWord(const TextData *textData) {
    char longestWord[MAX_WORD_LENGTH] = {0};
    for (int i = 0; i < textData->count; i++) {
        for (int j = 0; j < textData->wordList[i].count; j++) {
            if (strlen(textData->wordList[i].words[j]) > strlen(longestWord)) {
                strcpy(longestWord, textData->wordList[i].words[j]);
            }
        }
    }
    printf("Longest Word: '%s'\n", longestWord);
}

void reverseWords(const TextData *textData) {
    printf("Reversed Words:\n");
    for (int i = 0; i < textData->count; i++) {
        for (int j = textData->wordList[i].count - 1; j >= 0; j--) {
            printf("%s ", textData->wordList[i].words[j]);
        }
        printf("\n");
    }
}

void displayTextData(const TextData *textData) {
    printf("Text Data:\n");
    for (int i = 0; i < textData->count; i++) {
        for (int j = 0; j < textData->wordList[i].count; j++) {
            printf("%s ", textData->wordList[i].words[j]);
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    TextData textData;
    loadTextData(argv[1], &textData);
    displayTextData(&textData);
    printWordFrequency(&textData);
    findLongestWord(&textData);
    reverseWords(&textData);

    return EXIT_SUCCESS;
}