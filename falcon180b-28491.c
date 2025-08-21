//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 10
#define MAX_SENTENCE_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int frequency;
} WordFrequency;

typedef struct {
    WordFrequency words[MAX_SENTENCE_LENGTH];
    int numWords;
} SentenceFrequency;

void initializeSentenceFrequency(SentenceFrequency *sentenceFrequency) {
    for (int i = 0; i < MAX_SENTENCE_LENGTH; i++) {
        sentenceFrequency->words[i].frequency = 0;
    }
    sentenceFrequency->numWords = 0;
}

void addWordToSentenceFrequency(SentenceFrequency *sentenceFrequency, char *word) {
    for (int i = 0; i < MAX_SENTENCE_LENGTH; i++) {
        if (strcmp(sentenceFrequency->words[i].word, word) == 0) {
            sentenceFrequency->words[i].frequency++;
            return;
        }
    }
    if (sentenceFrequency->numWords < MAX_SENTENCE_LENGTH) {
        strcpy(sentenceFrequency->words[sentenceFrequency->numWords].word, word);
        sentenceFrequency->words[sentenceFrequency->numWords].frequency = 1;
        sentenceFrequency->numWords++;
    }
}

void printSentenceFrequency(SentenceFrequency *sentenceFrequency) {
    printf("Sentence Frequency:\n");
    for (int i = 0; i < MAX_SENTENCE_LENGTH; i++) {
        if (sentenceFrequency->words[i].frequency > 0) {
            printf("%s: %d\n", sentenceFrequency->words[i].word, sentenceFrequency->words[i].frequency);
        }
    }
}

void main() {
    SentenceFrequency sentenceFrequency;
    initializeSentenceFrequency(&sentenceFrequency);

    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    scanf("%s", sentence);

    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        char *word = token;
        while (*word!= '\0') {
            *word = tolower(*word);
            word++;
        }
        addWordToSentenceFrequency(&sentenceFrequency, token);
        token = strtok(NULL, " ");
    }

    printSentenceFrequency(&sentenceFrequency);
}