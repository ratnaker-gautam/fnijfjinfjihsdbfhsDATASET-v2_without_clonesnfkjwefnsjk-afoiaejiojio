//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 30

typedef struct {
    char word[MAX_WORD_LENGTH+1];
    int count;
} WordFrequency;

void initializeFrequencyTable(WordFrequency *table) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        table[i].word[0] = '\0';
        table[i].count = 0;
    }
}

void addWord(WordFrequency *table, char *word) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(table[i].word, word) == 0) {
            table[i].count++;
            return;
        }
    }
    strcpy(table[0].word, word);
    table[0].count = 1;
}

int main() {
    char input[1000];
    char *word;
    WordFrequency frequencyTable[MAX_WORDS];
    initializeFrequencyTable(frequencyTable);

    while (fgets(input, sizeof(input), stdin)!= NULL) {
        word = strtok(input, " \t\n\r\f\v,.?!;:");
        while (word!= NULL) {
            addWord(frequencyTable, word);
            word = strtok(NULL, " \t\n\r\f\v,.?!;:");
        }
    }

    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (frequencyTable[i].word[0]!= '\0') {
            printf("%s: %d\n", frequencyTable[i].word, frequencyTable[i].count);
        }
    }

    return 0;
}