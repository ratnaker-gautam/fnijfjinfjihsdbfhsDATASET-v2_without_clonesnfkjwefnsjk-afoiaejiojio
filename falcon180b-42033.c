//Falcon-180B DATASET v1.0 Category: Recursive ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_SENTENCE_LENGTH 500

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
    WordCount words[MAX_WORD_LENGTH];
} Sentence;

void initializeSentence(Sentence *sentence) {
    strcpy(sentence->sentence, "");
    sentence->length = 0;
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        sentence->words[i].count = 0;
        strcpy(sentence->words[i].word, "");
    }
}

void addWord(Sentence *sentence, char *word) {
    int wordLength = strlen(word);
    if (wordLength > MAX_WORD_LENGTH) {
        printf("Error: Word '%s' is too long.\n", word);
        return;
    }
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        if (strcmp(sentence->words[i].word, "") == 0) {
            strcpy(sentence->words[i].word, word);
            sentence->words[i].count = 1;
            break;
        } else if (strcmp(sentence->words[i].word, word) == 0) {
            sentence->words[i].count++;
            break;
        }
    }
}

void printWordsAndCounts(Sentence *sentence) {
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        if (strcmp(sentence->words[i].word, "")!= 0) {
            printf("%s: %d\n", sentence->words[i].word, sentence->words[i].count);
        }
    }
}

int main() {
    Sentence sentence;
    initializeSentence(&sentence);

    char input[MAX_SENTENCE_LENGTH];
    while (fgets(input, MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        int length = strlen(input);
        if (length > MAX_SENTENCE_LENGTH) {
            printf("Error: Sentence is too long.\n");
            continue;
        }
        strcat(sentence.sentence, input);
        sentence.length += length;

        char *token = strtok(input, " ");
        while (token!= NULL) {
            addWord(&sentence, token);
            token = strtok(NULL, " ");
        }
    }

    printf("Sentence: %s\n", sentence.sentence);
    printWordsAndCounts(&sentence);

    return 0;
}