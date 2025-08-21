//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50
#define ALPHABET_SIZE 26

typedef struct Word {
    char word[WORD_LENGTH];
    int count;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        if (isupper((unsigned char)str[i]))
            str[i] += 32;
    }
}

int charIsAlphabet(char c) {
    if (isalpha((unsigned char)c))
        return 1;
    else
        return 0;
}

int stringIsAlpha(char *str) {
    for (int i = 0; str[i]; i++) {
        if (!charIsAlphabet(str[i]))
            return 0;
    }
    return 1;
}

void processWord(Word *words, int *numWords, char *line) {
    int wordIndex = *numWords;
    toLowerCase(line);
    char *token = strtok(line, " ");

    while (token != NULL) {
        if (stringIsAlpha(token)) {
            strcpy(words[wordIndex].word, token);
            words[wordIndex].count = 1;
            (*numWords)++;
        }

        if (*numWords == MAX_WORDS) {
            printf("Maximum number of words reached, exiting.\n");
            exit(EXIT_FAILURE);
        }

        token = strtok(NULL, " ");
    }
}

void printResults(Word *words, int numWords) {
    printf("\nWord frequencies:\n");

    for (int i = 0; i < numWords; i++) {
        int index = words[i].word[0] - 'a';
        if (index < 0 || index >= ALPHABET_SIZE) {
            printf("Word '%s' is not a valid alphabet character, skipping.\n", words[i].word);
            continue;
        }

        printf("\'%c'\t:%s\t%d\n", 'a' + index, words[i].word, words[i].count);
    }
}

int main() {
    Word words[MAX_WORDS];
    int numWords = 0;

    char line[1024];

    while (1) {
        printf("Enter a line or type 'quit' to exit: ");
        fgets(line, sizeof(line), stdin);

        if (strcmp(line, "quit\n") == 0)
            break;

        processWord(words, &numWords, line);
    }

    printResults(words, numWords);

    return EXIT_SUCCESS;
}