//MISTRAL-7B DATASET v1.0 Category: Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 50
#define WORD_LENGTH 50

typedef struct Word {
    char str[WORD_LENGTH];
    int count;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

bool isLetter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

void splitWord(char *word, char delimiter, Word words[MAX_WORDS]) {
    int i = 0;
    int index = 0;
    bool inWord = false;

    toLowerCase(word);

    for (int j = 0; word[j]; j++) {
        if (isLetter(word[j])) {
            if (!inWord) {
                strncpy(words[index].str, word, WORD_LENGTH);
                index++;
                inWord = true;
                i = 0;
            }

            words[index].str[i] = word[j];
            i++;
        }

        if (word[j] == delimiter) {
            words[index].count++;
            inWord = false;
        }
    }

    if (inWord) {
        strncpy(words[index].str, word, WORD_LENGTH);
        words[index].count++;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    Word words[MAX_WORDS];
    int numWords = 0;
    char line[1024];

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \t\n\r,;.");

        while (token != NULL) {
            splitWord(token, ' ', words);
            numWords++;
            token = strtok(NULL, " \t\n\r,;.");
        }
    }

    fclose(file);

    printf("Total words: %d\n", numWords);
    printf("Top 5 most frequent words:\n");

    for (int i = 0; i < 5 && i < numWords; i++) {
        printf("%s: %d\n", words[i].str, words[i].count);
    }

    return 0;
}