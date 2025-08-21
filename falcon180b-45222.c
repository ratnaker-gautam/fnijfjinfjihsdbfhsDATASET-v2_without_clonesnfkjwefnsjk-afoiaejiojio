//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char *word;
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *) a;
    WordFrequency *wordB = (WordFrequency *) b;

    return wordA->frequency - wordB->frequency;
}

void generateRandomText(char *text, int length) {
    const char *characters = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz ";
    for (int i = 0; i < length; i++) {
        text[i] = characters[rand() % strlen(characters)];
    }
    text[length - 1] = '\0';
}

int countWords(char *text) {
    int count = 0;
    char *word = strtok(text, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

void printWordFrequencies(WordFrequency *frequencies, int size) {
    qsort(frequencies, size, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", frequencies[i].word, frequencies[i].frequency);
    }
}

int main() {
    srand(time(NULL));

    int length = rand() % 100 + 50;
    char *text = malloc(length * sizeof(char));
    generateRandomText(text, length);

    int wordCount = countWords(text);
    WordFrequency *frequencies = malloc(wordCount * sizeof(WordFrequency));

    char *word = strtok(text, " ");
    while (word!= NULL) {
        frequencies[wordCount - 1].word = word;
        frequencies[wordCount - 1].frequency = 1;
        wordCount--;
        word = strtok(NULL, " ");
    }

    for (int i = 0; i < wordCount; i++) {
        frequencies[i].frequency++;
    }

    printWordFrequencies(frequencies, wordCount);

    free(text);
    free(frequencies);

    return 0;
}