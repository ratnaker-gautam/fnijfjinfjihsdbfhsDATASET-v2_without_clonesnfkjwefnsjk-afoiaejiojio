//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LEN 20
#define HASH_SIZE 10000

typedef struct {
    char word[WORD_LEN];
    int count;
} HashEntry;

HashEntry hashTable[HASH_SIZE];

unsigned int hashFunction(const char *str) {
    unsigned int hash = 5381;
    int c;

    while ((c = *str++))
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    return hash % HASH_SIZE;
}

void addWord(const char *word) {
    unsigned int index = hashFunction(word);

    for (HashEntry *entry = hashTable + index; entry->count > 0; entry++) {
        if (strcasecmp(entry->word, word) == 0) {
            entry->count++;
            return;
        }
    }

    strcpy(hashTable[index].word, word);
    hashTable[index].count = 1;
}

int main() {
    char line[1024], word[WORD_LEN];
    int spam = 0;

    freopen("input.txt", "r", stdin);

    while (fgets(line, sizeof(line), stdin)) {
        char *token = strtok(line, " .,\n");

        while (token != NULL) {
            for (int i = 0; i < strlen(token); i++)
                token[i] = tolower(token[i]);

            addWord(token);
            token = strtok(NULL, " .,\n");
        }
    }

    freopen("spam.txt", "r", stdin);

    while (fgets(line, sizeof(line), stdin)) {
        char *token = strtok(line, " .,\n");

        while (token != NULL) {
            for (int i = 0; i < strlen(token); i++)
                token[i] = tolower(token[i]);

            if (hashTable[hashFunction(token)].count > 5) {
                spam = 1;
                break;
            }

            token = strtok(NULL, " .,\n");
        }

        if (spam)
            break;
    }

    if (spam)
        printf("Spam detected!\n");

    return 0;
}