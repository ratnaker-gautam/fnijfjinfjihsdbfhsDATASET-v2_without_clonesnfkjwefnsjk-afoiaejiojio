//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000
#define VOCABULARY_SIZE 10000
#define NUM_WORDS_TO_GENERATE 10
#define WORD_LENGTH_RANGE 3
#define SENTENCE_LENGTH_RANGE 10

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
} Sentence;

void generateRandomWord(char* word, int length) {
    for (int i = 0; i < length; i++) {
        word[i] = 'a' + rand() % 26;
    }
    word[length] = '\0';
}

void generateRandomSentence(Sentence* sentence, int length) {
    for (int i = 0; i < length; i++) {
        generateRandomWord(sentence->sentence + i * MAX_WORD_LENGTH, rand() % WORD_LENGTH_RANGE + 3);
        sentence->sentence[i * MAX_WORD_LENGTH + rand() % MAX_WORD_LENGTH] = '\0';
    }
    sentence->length = length;
}

int compareWordFrequencies(const void* a, const void* b) {
    const WordFrequency* w1 = (const WordFrequency*)a;
    const WordFrequency* w2 = (const WordFrequency*)b;
    return w2->frequency - w1->frequency;
}

int main() {
    FILE* vocabularyFile = fopen("vocabulary.txt", "r");
    if (vocabularyFile == NULL) {
        printf("Error: could not open vocabulary file.\n");
        return 1;
    }

    WordFrequency vocabulary[VOCABULARY_SIZE];
    int numWordsInVocabulary = 0;

    char word[MAX_WORD_LENGTH];
    while (fscanf(vocabularyFile, "%s %d", word, &vocabulary[numWordsInVocabulary].frequency) == 2) {
        strcpy(vocabulary[numWordsInVocabulary].word, word);
        numWordsInVocabulary++;
        if (numWordsInVocabulary >= VOCABULARY_SIZE) {
            break;
        }
    }

    fclose(vocabularyFile);

    qsort(vocabulary, numWordsInVocabulary, sizeof(WordFrequency), compareWordFrequencies);

    Sentence sentence;
    generateRandomSentence(&sentence, NUM_WORDS_TO_GENERATE);

    printf("Alien sentence: %s\n", sentence.sentence);

    return 0;
}