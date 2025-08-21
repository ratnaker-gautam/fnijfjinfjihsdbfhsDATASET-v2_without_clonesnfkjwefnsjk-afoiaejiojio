//MISTRAL-7B DATASET v1.0 Category: Text Summarizer ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define LENGTH 100
#define FREQUENCY 25

typedef struct {
    char word[LENGTH];
    int count;
} Word;

void toLower(char *str) {
    int i;
    for (i = 0; str[i]; i++)
        str[i] = tolower(str[i]);
}

int isDelimiter(char c) {
    switch (c) {
        case '.':
        case '?' :
        case '!':
            return 1;
        default:
            return 0;
    }
}

void processText(char *text) {
    Word *words;
    int numWords = 0, i;

    toLower(text);
    words = calloc(FREQUENCY, sizeof(Word));

    for (i = 0; text[i]; i++) {
        if (isalpha(text[i])) {
            int j;
            for (j = 0; j < numWords; j++) {
                if (strcmp(words[j].word, text + i) == 0) {
                    words[j].count++;
                    break;
                }
            }
            if (j == numWords) {
                strncpy(words[numWords++].word, text + i, LENGTH - 1);
                words[numWords - 1].count = 1;
            }
        }
        if (!isalpha(text[i]) && text[i] != ' ') {
            if (i && isDelimiter(text[i - 1])) continue;
            if (numWords) printf(" %s", words[--numWords].word);
            putchar(text[i]);
        }
    }

    if (numWords) printf(" %s", words[numWords - 1].word);
    free(words);
}

int main() {
    char text[200] = "The quick brown fox jumps over the lazy dog. The dog barked and the fox ran away.";
    processText(text);
    return 0;
}

#undef FREQUENCY
#define FREQUENCY 50