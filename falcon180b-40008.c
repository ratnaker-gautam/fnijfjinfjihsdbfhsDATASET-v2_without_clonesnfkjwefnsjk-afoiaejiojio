//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORDS 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

typedef struct {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
    WordFrequency words[MAX_WORDS];
} Sentence;

void InitializeSentence(Sentence* sentence) {
    memset(sentence, 0, sizeof(Sentence));
}

void AddWord(Sentence* sentence, const char* word) {
    int length = strlen(word);
    if (length > MAX_WORD_LENGTH) {
        return;
    }

    for (int i = 0; i < sentence->length; i++) {
        if (strcmp(sentence->words[i].word, word) == 0) {
            sentence->words[i].count++;
            return;
        }
    }

    if (sentence->length >= MAX_WORDS) {
        return;
    }

    strcpy(sentence->words[sentence->length].word, word);
    sentence->words[sentence->length].count = 1;
    sentence->length++;
}

void PrintSentence(const Sentence* sentence) {
    printf("Sentence: %s\n", sentence->sentence);

    for (int i = 0; i < sentence->length; i++) {
        printf("Word: %s, Frequency: %d\n", sentence->words[i].word, sentence->words[i].count);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    Sentence sentence;
    InitializeSentence(&sentence);

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word)!= EOF) {
        AddWord(&sentence, word);
    }

    fclose(file);

    PrintSentence(&sentence);

    return 0;
}