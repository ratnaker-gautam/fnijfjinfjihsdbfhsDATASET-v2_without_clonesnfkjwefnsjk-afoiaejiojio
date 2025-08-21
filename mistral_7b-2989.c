//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct Word {
    char str[WORD_LENGTH];
    int count;
} Word;

void readWordsFromFile(const char *filename, Word words[]);
void toLowerCase(char *str);
bool isDelimiter(char c);
void processWord(const char *word, Word words[]);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    Word words[MAX_WORDS];
    readWordsFromFile(argv[1], words);

    printf("\nWord Frequencies:\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].str, words[i].count);
        }
    }

    return 0;
}

void readWordsFromFile(const char *filename, Word words[]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(1);
    }

    char line[1024];
    bool inWord = false;
    int wordIndex = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        for (int i = 0; i < strlen(line); i++) {
            toLowerCase(&line[i]);
            if (isalnum(line[i])) {
                if (!inWord) {
                    inWord = true;
                    strncpy(words[wordIndex].str, &line[i], WORD_LENGTH);
                    words[wordIndex].count = 1;
                    wordIndex++;
                } else if (strcmp(words[wordIndex - 1].str, &line[i]) == 0) {
                    words[wordIndex - 1].count++;
                }
            } else if (inWord) {
                inWord = false;
            }
        }
    }

    fclose(file);
}

void toLowerCase(char *str) {
    for (int i = 0; i < strlen(str); i++) {
        str[i] = tolower(str[i]);
    }
}

bool isDelimiter(char c) {
    return (c == ' ' || c == '\n' || c == '\t');
}

void processWord(const char *word, Word words[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].str, word) == 0) {
            words[i].count++;
            return;
        }
    }

    for (int i = MAX_WORDS - 1; i > 0; i--) {
        if (strlen(words[i].str) == 0) {
            strcpy(words[i].str, word);
            words[i].count = 1;
            return;
        }
    }

    for (int i = 0; i < MAX_WORDS - 1; i++) {
        words[i] = words[i + 1];
    }

    strcpy(words[MAX_WORDS - 1].str, word);
    words[MAX_WORDS - 1].count = 1;
}