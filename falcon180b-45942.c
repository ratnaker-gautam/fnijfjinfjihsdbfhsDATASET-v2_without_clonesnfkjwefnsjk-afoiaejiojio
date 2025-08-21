//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 100

typedef struct {
    char *word;
    int count;
} WordFrequency;

void initializeFrequencyTable(WordFrequency *frequencyTable, int size) {
    for (int i = 0; i < size; i++) {
        frequencyTable[i].word = (char *) malloc(MAX_WORD_LENGTH * sizeof(char));
        frequencyTable[i].count = 0;
    }
}

void updateFrequencyTable(WordFrequency *frequencyTable, char *word) {
    int wordLength = strlen(word);
    if (wordLength > MAX_WORD_LENGTH) {
        printf("Error: Word length exceeds maximum limit.\n");
        return;
    }
    int index = hash(word);
    for (int i = 0; i < MAX_SENTENCE_LENGTH; i++) {
        if (frequencyTable[index].word == NULL) {
            frequencyTable[index].word = (char *) malloc(MAX_WORD_LENGTH * sizeof(char));
            strcpy(frequencyTable[index].word, word);
            frequencyTable[index].count = 1;
            return;
        }
        if (strcmp(frequencyTable[index].word, word) == 0) {
            frequencyTable[index].count++;
            return;
        }
        index = (index + 1) % MAX_SENTENCE_LENGTH;
    }
}

int hash(char *word) {
    int sum = 0;
    for (int i = 0; i < strlen(word); i++) {
        sum += tolower(word[i]);
    }
    return sum % MAX_SENTENCE_LENGTH;
}

void printFrequencyTable(WordFrequency *frequencyTable, int size) {
    printf("Word\tFrequency\n");
    for (int i = 0; i < size; i++) {
        if (frequencyTable[i].word == NULL) {
            continue;
        }
        printf("%s\t%d\n", frequencyTable[i].word, frequencyTable[i].count);
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    int sentenceLength = strlen(sentence);
    if (sentenceLength > MAX_SENTENCE_LENGTH) {
        printf("Error: Sentence length exceeds maximum limit.\n");
        return 1;
    }
    char *token = strtok(sentence, ",.?!;:-_\"'");
    WordFrequency frequencyTable[MAX_SENTENCE_LENGTH];
    initializeFrequencyTable(frequencyTable, MAX_SENTENCE_LENGTH);
    while (token!= NULL) {
        updateFrequencyTable(frequencyTable, token);
        token = strtok(NULL, ",.?!;:-_\"'");
    }
    printFrequencyTable(frequencyTable, MAX_SENTENCE_LENGTH);
    return 0;
}