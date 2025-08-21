//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH+1];
    int frequency;
} WordFrequency;

typedef struct {
    WordFrequency words[MAX_WORDS];
    int numWords;
} WordFrequencyTable;

void initWordFrequencyTable(WordFrequencyTable* table) {
    table->numWords = 0;
}

bool addWord(WordFrequencyTable* table, const char* word) {
    if (table->numWords >= MAX_WORDS) {
        return false;
    }

    char lowerWord[MAX_WORD_LENGTH+1];
    strcpy(lowerWord, word);
    for (int i = 0; i < strlen(lowerWord); i++) {
        lowerWord[i] = tolower(lowerWord[i]);
    }

    int index = 0;
    while (index < table->numWords && strcmp(table->words[index].word, lowerWord)!= 0) {
        index++;
    }

    if (index == table->numWords) {
        strcpy(table->words[index].word, lowerWord);
        table->words[index].frequency = 1;
        table->numWords++;
    } else {
        table->words[index].frequency++;
    }

    return true;
}

void printWordFrequencyTable(const WordFrequencyTable* table) {
    for (int i = 0; i < table->numWords; i++) {
        printf("%s: %d\n", table->words[i].word, table->words[i].frequency);
    }
}

int main() {
    char input[MAX_WORD_LENGTH+1];
    WordFrequencyTable table;
    initWordFrequencyTable(&table);

    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        char* word = strtok(input, ",.?!;:");
        while (word!= NULL) {
            addWord(&table, word);
            word = strtok(NULL, ",.?!;:");
        }
    }

    printWordFrequencyTable(&table);

    return 0;
}