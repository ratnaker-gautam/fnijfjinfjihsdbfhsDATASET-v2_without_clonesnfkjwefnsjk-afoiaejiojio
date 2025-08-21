//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_SIZE 100

typedef struct {
    char* word;
    int count;
} WordFrequency;

WordFrequency* createWordFrequencyTable(char* input) {
    WordFrequency* table = malloc(sizeof(WordFrequency) * 10000);
    memset(table, 0, sizeof(WordFrequency) * 10000);

    char* word = strtok(input, " ");
    while (word!= NULL) {
        int i;
        for (i = 0; i < strlen(word); i++) {
            if (!isalpha(word[i])) {
                word[i] = '\0';
            }
        }
        WordFrequency* frequency = table;
        while (frequency->word!= NULL) {
            if (strcmp(word, frequency->word) == 0) {
                frequency->count++;
                break;
            }
            frequency++;
        }
        if (frequency->word == NULL) {
            frequency->word = strdup(word);
            frequency->count = 1;
        }
        word = strtok(NULL, " ");
    }

    return table;
}

void printWordFrequencyTable(WordFrequency* table, int numWords) {
    printf("Word\tFrequency\n");
    int i;
    for (i = 0; i < numWords; i++) {
        if (table[i].word!= NULL) {
            printf("%s\t%d\n", table[i].word, table[i].count);
        }
    }
}

int main() {
    char input[MAX_WORD_SIZE];
    printf("Enter some text:\n");
    fgets(input, MAX_WORD_SIZE, stdin);

    WordFrequency* table = createWordFrequencyTable(input);
    int numWords = 0;
    while (table[numWords].word!= NULL) {
        numWords++;
    }

    printWordFrequencyTable(table, numWords);

    return 0;
}