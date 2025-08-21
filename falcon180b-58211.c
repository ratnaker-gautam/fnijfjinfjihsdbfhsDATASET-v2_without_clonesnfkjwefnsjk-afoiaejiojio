//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20
#define THRESHOLD 5

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void initializeFrequencyTable(WordFrequency *table) {
    for (int i = 0; i < MAX_WORDS; i++) {
        table[i].count = 0;
    }
}

void updateFrequencyTable(WordFrequency *table, char *word) {
    int index = hash(word);
    table[index].count++;
}

int hash(char *word) {
    int sum = 0;
    for (int i = 0; i < strlen(word); i++) {
        sum += tolower(word[i]);
    }
    return sum % MAX_WORDS;
}

int isSpam(char *message, WordFrequency *table) {
    int totalWords = 0;
    int spamWords = 0;
    char *word = strtok(message, " ");
    while (word!= NULL) {
        totalWords++;
        WordFrequency *entry = &table[hash(word)];
        if (entry->count >= THRESHOLD) {
            spamWords++;
        }
        word = strtok(NULL, " ");
    }
    if (spamWords >= THRESHOLD * totalWords / 100) {
        return 1;
    }
    return 0;
}

int main() {
    srand(time(NULL));
    WordFrequency frequencyTable[MAX_WORDS];
    initializeFrequencyTable(frequencyTable);

    char *spamWords[] = {"viagra", "cialis", "levitra", "refinance", "mortgage", "loans", "insurance", "debt", "credit", "make money"};
    int numSpamWords = sizeof(spamWords) / sizeof(spamWords[0]);

    for (int i = 0; i < numSpamWords; i++) {
        updateFrequencyTable(frequencyTable, spamWords[i]);
    }

    char *message = "Get rich quick with our amazing investment opportunity! Refinance your home and make money fast! Buy cheap Viagra now!";
    int isSpamMessage = isSpam(message, frequencyTable);

    if (isSpamMessage) {
        printf("This message is spam.\n");
    } else {
        printf("This message is not spam.\n");
    }

    return 0;
}