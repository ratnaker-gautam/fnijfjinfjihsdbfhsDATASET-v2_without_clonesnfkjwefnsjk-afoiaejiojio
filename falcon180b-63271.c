//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCES 1000
#define MAX_WORDS 1000

struct Word {
    char *word;
    int count;
};

struct Sentence {
    char *text;
    struct Word *words[MAX_WORDS];
    int numWords;
};

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void addWord(struct Sentence *sentence, char *word) {
    int i;
    for (i = 0; i < sentence->numWords; i++) {
        if (strcmp(word, sentence->words[i]->word) == 0) {
            sentence->words[i]->count++;
            return;
        }
    }
    if (sentence->numWords == MAX_WORDS) {
        printf("Error: Too many unique words in sentence.\n");
        exit(1);
    }
    sentence->words[sentence->numWords++] = (struct Word *)malloc(sizeof(struct Word));
    sentence->words[sentence->numWords - 1]->word = strdup(word);
    sentence->words[sentence->numWords - 1]->count = 1;
}

int main() {
    char input[1024];
    char *word;
    struct Sentence sentence = {0};
    int i, j;

    printf("Enter a sentence: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    word = strtok(input, ",.?!;:");
    while (word!= NULL) {
        addWord(&sentence, word);
        word = strtok(NULL, ",.?!;:");
    }

    qsort(sentence.words, sentence.numWords, sizeof(struct Word *), compareWords);

    for (i = 0; i < sentence.numWords; i++) {
        printf("%s: %d\n", sentence.words[i]->word, sentence.words[i]->count);
    }

    return 0;
}