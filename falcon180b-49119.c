//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
    WordCount words[MAX_WORD_LENGTH];
} Sentence;

void initializeSentence(Sentence* sentence) {
    strcpy(sentence->sentence, "");
    sentence->length = 0;
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        strcpy(sentence->words[i].word, "");
        sentence->words[i].count = 0;
    }
}

void addWord(Sentence* sentence, char* word) {
    int index = 0;
    while (sentence->words[index].word[0]!= '\0' && index < MAX_WORD_LENGTH) {
        index++;
    }
    strcpy(sentence->words[index].word, word);
    sentence->words[index].count = 1;
    sentence->length++;
}

void printSentence(Sentence* sentence) {
    printf("Sentence: %s\n", sentence->sentence);
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        if (sentence->words[i].word[0]!= '\0') {
            printf("Word %d: %s (%d)\n", i, sentence->words[i].word, sentence->words[i].count);
        }
    }
}

void translateCat(char* input, Sentence* output) {
    char* word = strtok(input, " ");
    while (word!= NULL) {
        if (strcmp(word, "meow") == 0) {
            strcpy(word, "purr");
        }
        addWord(output, word);
        word = strtok(NULL, " ");
    }
}

int main() {
    Sentence input, output;
    initializeSentence(&input);
    initializeSentence(&output);

    printf("Enter a sentence to translate into Cat:\n");
    fgets(input.sentence, MAX_SENTENCE_LENGTH, stdin);

    translateCat(input.sentence, &output);

    printf("Translated sentence:\n");
    printSentence(&output);

    return 0;
}