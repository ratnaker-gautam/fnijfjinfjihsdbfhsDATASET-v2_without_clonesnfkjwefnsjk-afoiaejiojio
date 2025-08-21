//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: Alan Turing
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

void toLower(char *str) {
    for (int i = 0; str[i]; i++)
        str[i] = tolower(str[i]);
}

int isDelimiter(char c) {
    return c == ' ' || c == '\n' || c == '\t';
}

void processWord(Word *words, int *numWords, char *line) {
    int i = 0;
    int wordLength = 0;

    toLower(line);

    while (line[i] != '\0' && wordLength < WORD_LENGTH) {
        if (isDelimiter(line[i])) {
            if (wordLength > 0) {
                strncpy(words[*numWords].word, line, wordLength);
                words[*numWords].count = 1;
                (*numWords)++;

                if (*numWords == MAX_WORDS) {
                    printf("Error: Maximum number of words reached.\n");
                    exit(1);
                }

                wordLength = 0;
            }

            line[i] = ' ';
        } else {
            line[i] = line[i];
            wordLength++;
        }

        i++;
    }

    if (wordLength > 0) {
        strncpy(words[*numWords].word, line, wordLength);
        words[*numWords].count = 1;
        (*numWords)++;
    }
}

int main() {
    Word words[MAX_WORDS];
    int numWords = 0;
    char line[1024];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        processWord(words, &numWords, line);
    }

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}