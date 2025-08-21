//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} word_t;

void toLowerCase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

int isDelimiter(char c) {
    return (c == ' ' || c == '\n' || c == '\t');
}

void extractWord(char *line, word_t *words, int *numWords, int index) {
    int start = index;
    while (!isDelimiter(line[index]) && line[index] != '\0') {
        index++;
    }
    if (line[index] == '\0') {
        words[*numWords].count = index - start;
        strncpy(words[*numWords].word, &line[start], index - start);
        (*numWords)++;
        return;
    }
    words[*numWords].word[index - start] = '\0';
    words[*numWords].count = index - start;
    (*numWords)++;
}

void processLine(char *line, word_t words[MAX_WORDS], int *numWords) {
    int index = 0;
    toLowerCase(line);
    while (*line != '\0') {
        if (isDelimiter(*line)) {
            if (index > 0) {
                extractWord(line, words, numWords, index);
            }
            line++;
            continue;
        }
        index++;
        line++;
    }
    extractWord(line, words, numWords, index);
}

int main() {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    word_t words[MAX_WORDS];
    int numWords = 0;
    char line[1024];

    while (fgets(line, sizeof(line), file) != NULL) {
        processLine(line, words, &numWords);
    }

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(file);
    return 0;
}