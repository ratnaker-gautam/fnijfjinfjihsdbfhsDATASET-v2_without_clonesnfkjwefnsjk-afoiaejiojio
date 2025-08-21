//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LEN 50

typedef struct {
    char word[WORD_LEN];
    int count;
} WordFrequency;

void toLower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isDelimiter(char c) {
    return (isspace(c) || c == '\'' || c == ',' || c == '.' || c == '!' || c == '?' || c == ';' || c == ':' || c == '(' || c == ')' || c == '[' || c == ']' || c == '{' || c == '}');
}

void processWord(WordFrequency *freqTable, char *word) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(freqTable[i].word, word) == 0) {
            freqTable[i].count++;
            return;
        }
    }

    for (int i = 0; i < MAX_WORDS - 1; i++) {
        freqTable[i] = freqTable[i + 1];
    }

    strcpy(freqTable[MAX_WORDS - 1].word, word);
    freqTable[MAX_WORDS - 1].count = 1;
}

int main() {
    WordFrequency freqTable[MAX_WORDS];
    char line[1024], word[WORD_LEN];
    int lineNum = 0;

    FILE *file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Unable to open file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)) {
        lineNum++;
        char *token = strtok(line, " \t\n\r,\";:!?()[]{}");

        while (token != NULL) {
            toLower(token);

            int len = strlen(token);
            if (len > 0 && len < WORD_LEN) {
                processWord(freqTable, token);
            }

            token = strtok(NULL, " \t\n\r,\";:!?()[]{}");
        }
    }

    fclose(file);

    printf("Word Frequency Table:\n");

    for (int i = 0; i < MAX_WORDS && strcmp(freqTable[i].word, "\0"); i++) {
        printf("%s : %d\n", freqTable[i].word, freqTable[i].count);
    }

    return 0;
}