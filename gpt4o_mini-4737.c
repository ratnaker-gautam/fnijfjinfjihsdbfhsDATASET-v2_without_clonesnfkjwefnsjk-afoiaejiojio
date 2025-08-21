//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: multivariable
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

int isWordCharacter(char c) {
    return isalnum(c) || c == '-';
}

void processTextFile(const char *filename, WordFrequency wordList[], int *wordCount, int *lineCount, int *charCount) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    char word[MAX_WORD_LENGTH];
    int inWord = 0;
    *lineCount = 0;
    *charCount = 0;
    *wordCount = 0;

    while (1) {
        char ch = fgetc(file);

        // Count characters
        (*charCount)++;

        // Check for end of file
        if (ch == EOF) break;

        // Check for new line
        if (ch == '\n') {
            (*lineCount)++;
            if (inWord) {
                inWord = 0; // End of a word
                word[*wordCount] = '\0';
                toLowerCase(word);
                int found = 0;
                for (int i = 0; i < *wordCount; i++) {
                    if (strcmp(wordList[i].word, word) == 0) {
                        wordList[i].count++;
                        found = 1;
                        break;
                    }
                }
                if (!found && *wordCount < MAX_WORDS) {
                    strcpy(wordList[*wordCount].word, word);
                    wordList[*wordCount].count = 1;
                    (*wordCount)++;
                }
                word[0] = '\0'; // Reset word buffer
            }
            continue;
        }

        // Check if character is part of a word
        if (isWordCharacter(ch)) {
            word[inWord++] = ch;
        } else {
            if (inWord) {
                inWord = 0; // End of a word
                word[*wordCount] = '\0';
                toLowerCase(word);
                int found = 0;
                for (int i = 0; i < *wordCount; i++) {
                    if (strcmp(wordList[i].word, word) == 0) {
                        wordList[i].count++;
                        found = 1;
                        break;
                    }
                }
                if (!found && *wordCount < MAX_WORDS) {
                    strcpy(wordList[*wordCount].word, word);
                    wordList[*wordCount].count = 1;
                    (*wordCount)++;
                }
                word[0] = '\0'; // Reset word buffer
            }
        }
    }

    fclose(file);
}

void printStatistics(WordFrequency wordList[], int wordCount, int lineCount, int charCount) {
    printf("Total Lines: %d\n", lineCount);
    printf("Total Characters (including spaces): %d\n", charCount);
    printf("Word Frequency:\n");

    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    WordFrequency wordList[MAX_WORDS];
    int wordCount, lineCount, charCount;

    processTextFile(argv[1], wordList, &wordCount, &lineCount, &charCount);
    printStatistics(wordList, wordCount, lineCount, charCount);

    return EXIT_SUCCESS;
}