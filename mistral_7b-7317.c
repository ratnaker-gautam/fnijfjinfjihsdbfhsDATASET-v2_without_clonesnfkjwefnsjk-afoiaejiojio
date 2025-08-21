//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct Word {
    char *word;
    int count;
} Word;

void toLower(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (isupper((unsigned char) str[i])) {
            str[i] += 32;
        }
    }
}

int isDelimiter(char c) {
    return (c == ' ' || c == '\t' || c == '\n');
}

int main() {
    Word words[MAX_WORDS];
    int numWords = 0;
    char line[1024];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *token = strtok(line, " \t\n");
        while (token != NULL) {
            int wordIndex = -1;

            // Check if word already exists in the hash table
            for (int i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    wordIndex = i;
                    break;
                }
            }

            // If word not found, add it to the hash table
            if (wordIndex < 0) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: too many words\n");
                    return 1;
                }

                toLower(token);
                words[numWords].word = malloc(strlen(token) + 1);
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, " \t\n");
        }
    }

    // Print results
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
        free(words[i].word);
    }

    return 0;
}