//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isDelimiter(char c) {
    return (c == ' ' || c == '\n' || c == '\t');
}

int main() {
    Word words[MAX_WORDS];
    int numWords = 0;

    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        toLowerCase(line); // convert to lowercase
        char *token = strtok(line, " .,\n\t"); // tokenize the line

        if (token == NULL) continue;

        int i;
        for (i = 0; i < numWords && strcmp(words[i].word, token); i++);

        if (i < numWords) { // word already in the list, increment count
            words[i].count++;
        } else { // new word, add it to the list
            if (numWords >= MAX_WORDS) {
                fprintf(stderr, "Max number of words reached.\n");
                break;
            }
            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;
        }

        while ((token = strtok(NULL, " .,\n\t")) != NULL) {
            for (i = 0; i < numWords && strcmp(words[i].word, token); i++);

            if (i < numWords) { // word already in the list, increment count
                words[i].count++;
            } else { // new word, add it to the list
                if (numWords >= MAX_WORDS) {
                    fprintf(stderr, "Max number of words reached.\n");
                    break;
                }
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }
        }
    }

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}