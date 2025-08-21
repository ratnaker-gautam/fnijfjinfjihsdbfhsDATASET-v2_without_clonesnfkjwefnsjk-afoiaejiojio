//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void initialize_word_frequency(WordFrequency* wf, const char* word) {
    strcpy(wf->word, word);
    wf->count = 0;
}

void update_word_frequency(WordFrequency* wf) {
    wf->count++;
}

int compare_word_frequency(const void* a, const void* b) {
    const WordFrequency* wa = (const WordFrequency*)a;
    const WordFrequency* wb = (const WordFrequency*)b;
    return strcmp(wa->word, wb->word);
}

void print_word_frequency(const WordFrequency* wf) {
    printf("%s: %d\n", wf->word, wf->count);
}

int main() {
    char input_text[MAX_WORDS * MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordFrequency word_frequency[MAX_WORDS];
    int num_words = 0;
    int i;

    printf("Enter some text: ");
    fgets(input_text, sizeof(input_text), stdin);

    char* token = strtok(input_text, ",.!?;:\"'");
    while (token!= NULL) {
        if (num_words >= MAX_WORDS) {
            printf("Too many words. Ignoring the rest.\n");
            break;
        }
        strcpy(word, token);
        initialize_word_frequency(&word_frequency[num_words], word);
        num_words++;
        token = strtok(NULL, ",.!?;:\"'");
    }

    qsort(word_frequency, num_words, sizeof(WordFrequency), compare_word_frequency);

    for (i = 0; i < num_words; i++) {
        print_word_frequency(&word_frequency[i]);
    }

    return 0;
}