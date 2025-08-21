//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 15
#define HASH_TABLE_SIZE 101

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int count;
} WordFrequency;

void initHashTable(WordFrequency *hashTable) {
    for (int i = 0; i <= HASH_TABLE_SIZE; i++) {
        hashTable[i].count = 0;
        strcpy(hashTable[i].word, "");
    }
}

int hash(char *word) {
    int sum = 0;
    while (*word) {
        sum += tolower(*word);
        word++;
    }
    return sum % HASH_TABLE_SIZE;
}

void insertWord(WordFrequency *hashTable, char *word) {
    int index = hash(word);
    WordFrequency *entry = &hashTable[index];

    if (entry->count == 0) {
        strcpy(entry->word, word);
        entry->count = 1;
    } else if (strcmp(entry->word, word) == 0) {
        entry->count++;
    }
}

void printHashTable(WordFrequency *hashTable) {
    for (int i = 0; i <= HASH_TABLE_SIZE; i++) {
        WordFrequency *entry = &hashTable[i];
        if (entry->count > 0) {
            printf("%-15s %d\n", entry->word, entry->count);
        }
    }
}

int main() {
    FILE *file;
    char word[MAX_WORD_LENGTH + 1];
    char line[256];
    WordFrequency hashTable[HASH_TABLE_SIZE];

    initHashTable(hashTable);

    if ((file = fopen("input.txt", "r")) == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.!?;:\"'");
        while (token!= NULL) {
            if (strlen(token) > MAX_WORD_LENGTH) {
                printf("Error: word is too long.\n");
                exit(1);
            }
            insertWord(hashTable, token);
            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(file);

    printHashTable(hashTable);

    return 0;
}