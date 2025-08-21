//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCES 1000
#define MAX_WORDS 50
#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
    WordFrequency words[MAX_WORDS];
} Sentence;

void initializeSentence(Sentence *sentence) {
    sentence->length = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        sentence->words[i].frequency = 0;
        strcpy(sentence->words[i].word, "");
    }
}

void addWord(Sentence *sentence, char *word) {
    int length = strlen(word);
    if (length > MAX_WORD_LENGTH) {
        length = MAX_WORD_LENGTH;
    }
    strncpy(sentence->words[sentence->length].word, word, length);
    sentence->words[sentence->length].frequency++;
    sentence->length++;
}

void printSentence(Sentence *sentence) {
    printf("Sentence: %s\n", sentence->sentence);
    printf("Length: %d\n", sentence->length);
    for (int i = 0; i < sentence->length; i++) {
        printf("Word: %s\n", sentence->words[i].word);
        printf("Frequency: %d\n", sentence->words[i].frequency);
    }
}

int main() {
    FILE *inputFile;
    char sentence[MAX_SENTENCE_LENGTH];
    int numSentences = 0;
    Sentence sentences[MAX_SENTENCES];

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(sentence, MAX_SENTENCE_LENGTH, inputFile)!= NULL) {
        if (numSentences >= MAX_SENTENCES) {
            printf("Maximum number of sentences reached.\n");
            break;
        }
        initializeSentence(&sentences[numSentences]);
        char *token = strtok(sentence, " ");
        while (token!= NULL) {
            addWord(&sentences[numSentences], token);
            token = strtok(NULL, " ");
        }
        numSentences++;
    }

    fclose(inputFile);

    for (int i = 0; i < numSentences; i++) {
        printSentence(&sentences[i]);
    }

    return 0;
}