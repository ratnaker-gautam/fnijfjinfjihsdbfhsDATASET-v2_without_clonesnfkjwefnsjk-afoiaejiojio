//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 100
#define MAX_LINE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    char *sentence;
    int length;
    WordCount *wordCounts;
} Sentence;

void initializeSentence(Sentence *sentence) {
    sentence->sentence = malloc(MAX_SENTENCE_LENGTH * sizeof(char));
    sentence->length = 0;
    sentence->wordCounts = malloc(MAX_WORD_LENGTH * sizeof(WordCount));
}

void freeSentence(Sentence *sentence) {
    free(sentence->sentence);
    free(sentence->wordCounts);
}

void addWord(Sentence *sentence, char *word) {
    int wordLength = strlen(word);
    if (wordLength > MAX_WORD_LENGTH - 1) {
        printf("Error: Word is too long.\n");
        return;
    }

    for (int i = 0; i < sentence->length; i++) {
        if (strcmp(sentence->wordCounts[i].word, word) == 0) {
            sentence->wordCounts[i].count++;
            return;
        }
    }

    strcpy(sentence->wordCounts[sentence->length].word, word);
    sentence->wordCounts[sentence->length].count = 1;
    sentence->length++;
}

void printWordCounts(Sentence *sentence) {
    for (int i = 0; i < sentence->length; i++) {
        printf("%s: %d\n", sentence->wordCounts[i].word, sentence->wordCounts[i].count);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    Sentence sentence;

    initializeSentence(&sentence);

    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            char *word = strtok(token, ",.?!;:");
            addWord(&sentence, word);
            token = strtok(NULL, ",.?!;:");
        }
    }

    printWordCounts(&sentence);

    freeSentence(&sentence);

    return 0;
}