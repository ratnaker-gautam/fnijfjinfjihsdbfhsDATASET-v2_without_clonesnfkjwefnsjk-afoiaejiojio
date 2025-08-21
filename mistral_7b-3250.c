//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE 10000

typedef struct Word {
    char *word;
    int count;
} Word;

void toLower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int hash(char *str) {
    int hash = 0;
    for (int i = 0; str[i]; i++) {
        hash = (hash * 31 + str[i]) % TABLE_SIZE;
    }
    return hash;
}

int main() {
    Word *table = calloc(TABLE_SIZE, sizeof(Word));
    char input[1024];
    int wordsRead = 0;

    printf("Enter text or type 'quit' to exit: \n");

    while (fgets(input, sizeof(input), stdin) != NULL) {
        toLower(input);
        char *token = strtok(input, " ,.!?\t\n");

        while (token != NULL) {
            int hIndex = hash(token);
            Word *w = &table[hIndex];

            int found = 0;
            for (int i = 0; i < strlen(w->word) && i < strlen(token); i++) {
                if (w->word[i] != token[i]) {
                    found = 1;
                    break;
                }
            }

            if (!found) {
                size_t len = strlen(token) + 1;
                w->word = realloc(w->word, len);
                strcpy(w->word, token);
                w->count = 1;
            } else {
                w->count++;
            }

            token = strtok(NULL, " ,.!?\t\n");
            wordsRead++;
        }
    }

    printf("Word frequencies:\n");

    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i].count > 0) {
            printf("%s: %d\n", table[i].word, table[i].count);
        }
    }

    free(table);
    return 0;
}