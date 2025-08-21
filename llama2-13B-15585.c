//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} Word;

typedef struct {
    Word words[10];
    int numWords;
} Sentence;

void initSentence(Sentence *s) {
    memset(s, 0, sizeof(Sentence));
}

void addWord(Sentence *s, char *word) {
    int i;
    for (i = 0; i < s->numWords; i++) {
        if (strcmp(s->words[i].word, word) == 0) {
            s->words[i].frequency++;
            return;
        }
    }
    if (s->numWords >= 10) {
        printf("Oops, sentence is too long! :(\n");
        return;
    }
    s->words[s->numWords++] = (Word) { .word = word, .frequency = 1 };
}

void printSentence(Sentence *s) {
    int i;
    for (i = 0; i < s->numWords; i++) {
        printf("%s %d times\n", s->words[i].word, s->words[i].frequency);
    }
}

int main() {
    Sentence sentence;
    initSentence(&sentence);

    char words[] = "The quick brown fox jumps over the lazy dog";
    char *word;
    int i;

    for (i = 0; i < strlen(words); i++) {
        word = words + i;
        addWord(&sentence, word);
    }

    printSentence(&sentence);

    return 0;
}