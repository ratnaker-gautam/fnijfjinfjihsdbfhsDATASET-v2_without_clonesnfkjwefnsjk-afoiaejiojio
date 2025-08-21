//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACY_LENGTH 50
#define MAX_CONSPIRACY_WORDS 10
#define CONSPIRACY_WORD_LIST_SIZE 100

typedef struct {
    char *word;
    int frequency;
} ConspiracyWord;

ConspiracyWord conspiracyWords[CONSPIRACY_WORD_LIST_SIZE] = {
    {"Illuminati", 10},
    {"NWO", 9},
    {"Chemtrails", 8},
    {"Flat Earth", 7},
    {"Moon Landing", 6},
    {"9/11", 5},
    {"Area 51", 4},
    {"Roswell", 3},
    {"JFK Assassination", 2},
    {"Bigfoot", 1}
};

int compareFrequency(const void *a, const void *b) {
    ConspiracyWord wordA = *(ConspiracyWord *)a;
    ConspiracyWord wordB = *(ConspiracyWord *)b;
    return wordB.frequency - wordA.frequency;
}

void generateRandomConspiracy(char *conspiracy, int length) {
    srand(time(NULL));
    qsort(conspiracyWords, CONSPIRACY_WORD_LIST_SIZE, sizeof(ConspiracyWord), compareFrequency);

    int i = 0;
    while (i < length) {
        ConspiracyWord word = conspiracyWords[rand() % CONSPIRACY_WORD_LIST_SIZE];
        int wordLength = strlen(word.word);
        if (i + wordLength <= length) {
            strcat(conspiracy, word.word);
            strcat(conspiracy, " ");
            i += wordLength + 1;
        }
    }

    conspiracy[length - 1] = '\0';
}

int main() {
    char conspiracy[MAX_CONSPIRACY_LENGTH];
    int length = rand() % MAX_CONSPIRACY_LENGTH + 1;

    generateRandomConspiracy(conspiracy, length);

    printf("Random Conspiracy Theory: %s\n", conspiracy);

    return 0;
}