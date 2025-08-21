//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 50
#define MAX_SENTENCE_LENGTH 200
#define MAX_SENTENCES 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    int sentenceLength;
    int wordCount;
    WordFrequency words[MAX_SENTENCE_LENGTH];
} SentenceStatistics;

void initializeSentence(SentenceStatistics *sentence) {
    sentence->sentenceLength = 0;
    sentence->wordCount = 0;
    for (int i = 0; i < MAX_SENTENCE_LENGTH; i++) {
        sentence->words[i].frequency = 0;
    }
}

void addWord(SentenceStatistics *sentence, char *word) {
    int length = strlen(word);
    if (length > MAX_WORD_LENGTH) {
        length = MAX_WORD_LENGTH;
    }
    strncpy(sentence->words[sentence->wordCount].word, word, length);
    sentence->words[sentence->wordCount].word[length] = '\0';
    sentence->words[sentence->wordCount].frequency++;
    sentence->wordCount++;
    if (sentence->wordCount == MAX_SENTENCE_LENGTH) {
        printf("Error: Maximum number of words in a sentence reached.\n");
        exit(1);
    }
    sentence->sentenceLength += length + 1;
}

void printSentenceStatistics(SentenceStatistics *sentence) {
    printf("Sentence length: %d\n", sentence->sentenceLength);
    printf("Number of words: %d\n", sentence->wordCount);
    printf("Words and their frequencies:\n");
    for (int i = 0; i < sentence->wordCount; i++) {
        printf("%s: %d\n", sentence->words[i].word, sentence->words[i].frequency);
    }
}

int main() {
    SentenceStatistics sentence;
    initializeSentence(&sentence);

    char input[MAX_SENTENCE_LENGTH];
    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        input[strcspn(input, "\n")] = '\0';
        char *token = strtok(input, ",.?!;:");
        while (token!= NULL) {
            addWord(&sentence, token);
            token = strtok(NULL, ",.?!;:");
        }
    }

    printSentenceStatistics(&sentence);

    return 0;
}