//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100

typedef struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

typedef struct HashTable {
    Word words[MAX_WORDS];
} HashTable;

int hash(char *word) {
    int hash = 0;
    while (*word) {
        hash = (hash * 31) ^ (*word++);
    }
    return hash % MAX_WORDS;
}

void add_word(HashTable *table, char *word) {
    int index = hash(word);
    int i;
    for (i = 0; i < MAX_WORDS && table->words[index].word[0]!= '\0'; index = (index + 1) % MAX_WORDS) {
        if (strcmp(table->words[index].word, word) == 0) {
            table->words[index].count++;
            return;
        }
    }
    if (i == MAX_WORDS) {
        printf("Hash table is full!\n");
        exit(1);
    }
    strcpy(table->words[index].word, word);
    table->words[index].count = 1;
}

int main() {
    HashTable table;
    memset(&table, 0, sizeof(table));
    FILE *file = fopen("dictionary.txt", "r");
    if (file == NULL) {
        printf("Could not open dictionary file!\n");
        exit(1);
    }
    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word)!= EOF) {
        add_word(&table, word);
    }
    fclose(file);

    char input[MAX_WORD_LENGTH];
    while (scanf("%s", input)!= EOF) {
        int index = hash(input);
        int i;
        for (i = 0; i < MAX_WORDS && table.words[index].word[0]!= '\0'; index = (index + 1) % MAX_WORDS) {
            if (strcmp(table.words[index].word, input) == 0) {
                printf("Correct\n");
            } else {
                printf("Incorrect\n");
            }
        }
    }

    return 0;
}