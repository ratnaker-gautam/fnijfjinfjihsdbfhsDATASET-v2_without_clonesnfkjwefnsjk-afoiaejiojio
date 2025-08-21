//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

void toLowerCase(char *str) {
    int i = 0;
    while (str[i]) {
        str[i] = tolower(str[i]);
        i++;
    }
}

int isAlphaNumeric(char c) {
    if ((isalpha(c) || isdigit(c) || c == '_'))
        return 1;
    return 0;
}

int main(int argc, char *argv[]) {
    Word words[MAX_WORDS];
    int numWords = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    char line[1024];
    int pos = 0;
    int wordStart = 0;
    int wordLen = 0;

    while (fgets(line, sizeof(line), file)) {
        toLowerCase(line);
        for (int i = 0; line[i]; i++) {
            if (isAlphaNumeric(line[i]) || line[i] == ' ') {
                if (wordStart) {
                    strncpy(words[numWords].word, line + wordStart, wordLen);
                    words[numWords].word[wordLen] = '\0';
                    words[numWords].count++;
                    numWords++;
                    wordStart = 0;
                    wordLen = 0;
                } else {
                    if (line[i] == ' ') {
                        wordLen = i - pos;
                        if (wordLen > 0) {
                            pos = i + 1;
                        }
                    }
                }
            }
        }
        if (wordStart) {
            strncpy(words[numWords].word, line + pos, WORD_LENGTH - pos);
            words[numWords].word[WORD_LENGTH - pos] = '\0';
            words[numWords].count++;
            numWords++;
        }
    }

    fclose(file);

    printf("\nWord Frequency Count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s : %d\n", words[i].word, words[i].count);
    }

    return 0;
}