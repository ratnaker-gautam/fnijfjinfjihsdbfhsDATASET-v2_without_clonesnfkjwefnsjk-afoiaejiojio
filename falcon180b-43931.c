//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SENTENCE_SIZE 1024
#define MAX_WORD_SIZE 64
#define MAX_WORDS 1000
#define MIN_WORD_SIZE 3
#define MAX_FREQUENCY 1000
#define MIN_FREQUENCY 1

typedef struct {
    char word[MAX_WORD_SIZE];
    int frequency;
} WordFrequency;

void countWords(char* sentence, WordFrequency* wordFrequencies) {
    char* word = strtok(sentence, " ");
    while (word!= NULL) {
        int wordSize = strlen(word);
        if (wordSize >= MIN_WORD_SIZE && wordSize <= MAX_WORD_SIZE) {
            for (int i = 0; i < MAX_WORDS; i++) {
                if (wordFrequencies[i].frequency == 0) {
                    strcpy(wordFrequencies[i].word, word);
                    wordFrequencies[i].frequency = 1;
                    break;
                } else if (strcmp(word, wordFrequencies[i].word) == 0) {
                    wordFrequencies[i].frequency++;
                    break;
                }
            }
        }
        word = strtok(NULL, " ");
    }
}

void printFrequencies(WordFrequency* wordFrequencies) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordFrequencies[i].frequency > 0) {
            printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
        }
    }
}

int main() {
    char input[MAX_SENTENCE_SIZE];
    WordFrequency wordFrequencies[MAX_WORDS];

    printf("Enter a sentence: ");
    fgets(input, MAX_SENTENCE_SIZE, stdin);

    countWords(input, wordFrequencies);

    printf("Word frequencies:\n");
    printFrequencies(wordFrequencies);

    return 0;
}