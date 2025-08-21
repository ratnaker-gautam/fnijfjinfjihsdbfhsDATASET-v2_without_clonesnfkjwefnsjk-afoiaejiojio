//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_SIZE 20
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordFrequency;

void initialize_frequencies(WordFrequency* frequencies) {
    for (int i = 0; i < MAX_WORD_COUNT; i++) {
        frequencies[i].word[0] = '\0';
        frequencies[i].count = 0;
    }
}

int compare_words(const void* a, const void* b) {
    return strcmp(*(char**)a, *(char**)b);
}

void count_words(char* text, WordFrequency* frequencies) {
    char* word = strtok(text, ",.?!;:");
    while (word!= NULL) {
        int word_index = find_word_index(word, frequencies);
        if (word_index == -1) {
            if (frequencies[0].word[0] == '\0') {
                strcpy(frequencies[0].word, word);
            } else {
                printf("Max word count reached.\n");
                return;
            }
        }
        frequencies[word_index].count++;
        word = strtok(NULL, ",.?!;:");
    }
}

int find_word_index(char* word, WordFrequency* frequencies) {
    qsort(frequencies, MAX_WORD_COUNT, sizeof(WordFrequency), compare_words);
    for (int i = 0; i < MAX_WORD_COUNT; i++) {
        if (strcmp(frequencies[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void print_frequencies(WordFrequency* frequencies) {
    qsort(frequencies, MAX_WORD_COUNT, sizeof(WordFrequency), compare_words);
    for (int i = 0; i < MAX_WORD_COUNT; i++) {
        if (frequencies[i].word[0]!= '\0') {
            printf("%s: %d\n", frequencies[i].word, frequencies[i].count);
        }
    }
}

int main() {
    char text[100000];
    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    WordFrequency frequencies[MAX_WORD_COUNT];
    initialize_frequencies(frequencies);

    count_words(text, frequencies);

    print_frequencies(frequencies);

    return 0;
}