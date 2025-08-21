//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int freq;
} WordFreq;

void init_word_freq(WordFreq* word_freq, int num_words) {
    for (int i = 0; i < num_words; i++) {
        word_freq[i].freq = 0;
        strcpy(word_freq[i].word, "");
    }
}

void update_word_freq(WordFreq* word_freq, char* word) {
    int i;
    for (i = 0; i < MAX_WORDS && strcmp(word_freq[i].word, word)!= 0; i++) {
        // do nothing
    }
    if (i < MAX_WORDS) {
        word_freq[i].freq++;
    }
}

void print_word_freq(WordFreq* word_freq, int num_words) {
    for (int i = 0; i < num_words && strcmp(word_freq[i].word, "")!= 0; i++) {
        printf("%s: %d\n", word_freq[i].word, word_freq[i].freq);
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: cannot open file %s\n", argv[1]);
        return 1;
    }

    char line[MAX_WORD_LEN];
    WordFreq word_freq[MAX_WORDS];
    init_word_freq(word_freq, MAX_WORDS);

    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            update_word_freq(word_freq, word);
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    print_word_freq(word_freq, MAX_WORDS);

    return 0;
}