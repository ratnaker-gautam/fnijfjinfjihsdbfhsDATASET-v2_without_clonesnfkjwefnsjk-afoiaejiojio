//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void init_word_frequency(WordFrequency* frequencies) {
    for (int i = 0; i < MAX_WORDS; i++) {
        frequencies[i].count = 0;
        strcpy(frequencies[i].word, "");
    }
}

void add_word(WordFrequency* frequencies, char* word) {
    bool found = false;
    int index = 0;
    while (index < MAX_WORDS &&!found) {
        if (strcmp(frequencies[index].word, word) == 0) {
            frequencies[index].count++;
            found = true;
        } else {
            index++;
        }
    }
    if (!found) {
        strcpy(frequencies[index].word, word);
        frequencies[index].count = 1;
    }
}

void print_frequencies(WordFrequency* frequencies) {
    printf("Word\tFrequency\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (frequencies[i].count > 0) {
            printf("%s\t%d\n", frequencies[i].word, frequencies[i].count);
        }
    }
}

int main() {
    char input_text[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordFrequency frequencies[MAX_WORDS];
    init_word_frequency(frequencies);

    printf("Enter text to analyze:\n");
    fgets(input_text, MAX_WORD_LENGTH, stdin);

    char* token = strtok(input_text, ",.?!;:");
    while (token!= NULL) {
        add_word(frequencies, token);
        token = strtok(NULL, ",.?!;:");
    }

    print_frequencies(frequencies);

    return 0;
}