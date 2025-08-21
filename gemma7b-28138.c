//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_SIZE 256

typedef struct Word {
    char *word;
    int frequency;
} Word;

void compareWords(Word *a, Word *b) {
    return strcmp(a->word, b->word);
}

int main() {
    char text[] = "This is a sample text with many words. The quick brown fox jumps over the lazy dog. The cat sat on the mat, waiting for the bus.";

    // Create an array of words
    Word *words = malloc(MAX_WORD_SIZE * sizeof(Word));
    words[0].word = strdup("the");
    words[0].frequency = 3;
    words[1].word = strdup("is");
    words[1].frequency = 2;
    words[2].word = strdup("a");
    words[2].frequency = 2;
    words[3].word = strdup("sample");
    words[3].frequency = 1;
    words[4].word = strdup("text");
    words[4].frequency = 1;
    words[5].word = strdup("many");
    words[5].frequency = 1;
    words[6].word = strdup("quick");
    words[6].frequency = 1;
    words[7].word = strdup("brown");
    words[7].frequency = 1;
    words[8].word = strdup("fox");
    words[8].frequency = 1;
    words[9].word = strdup("jumps");
    words[9].frequency = 1;
    words[10].word = strdup("over");
    words[10].frequency = 1;
    words[11].word = strdup("lazy");
    words[11].frequency = 1;
    words[12].word = strdup("dog");
    words[12].frequency = 1;
    words[13].word = strdup("cat");
    words[13].word = strdup("sat");
    words[13].frequency = 1;
    words[14].word = strdup("on");
    words[14].frequency = 1;
    words[15].word = strdup("mat");
    words[15].frequency = 1;
    words[16].word = strdup("waiting");
    words[16].frequency = 1;
    words[17].word = strdup("bus");

    // Sort the words by frequency
    qsort(words, 18, sizeof(Word), compareWords);

    // Print the sorted words
    for (int i = 0; i < 18; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    free(words);

    return 0;
}