//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20

typedef struct {
    char* word;
    int frequency;
} WordFrequency;

void initialize_word_frequency(WordFrequency* wf) {
    wf->word = NULL;
    wf->frequency = 0;
}

void update_word_frequency(WordFrequency* wf, char* word) {
    if (wf->word == NULL || strcmp(wf->word, word)!= 0) {
        if (wf->word!= NULL) {
            free(wf->word);
        }
        wf->word = strdup(word);
    }
    wf->frequency++;
}

int compare_word_frequency(const void* a, const void* b) {
    WordFrequency* wf_a = (WordFrequency*)a;
    WordFrequency* wf_b = (WordFrequency*)b;
    return wf_b->frequency - wf_a->frequency;
}

void print_word_frequency(WordFrequency* wf) {
    if (wf->word == NULL) {
        printf("(none)\n");
    } else {
        printf("%s: %d\n", wf->word, wf->frequency);
    }
}

int main() {
    char input_text[1000000];
    char* token;
    WordFrequency word_frequency;
    initialize_word_frequency(&word_frequency);

    printf("Enter text to analyze:\n");
    fgets(input_text, sizeof(input_text), stdin);
    input_text[strcspn(input_text, "\n")] = '\0';

    token = strtok(input_text, ",.?!;:\"'");
    while (token!= NULL) {
        update_word_frequency(&word_frequency, token);
        token = strtok(NULL, ",.?!;:\"'");
    }

    qsort(word_frequency.word, word_frequency.frequency, sizeof(WordFrequency), compare_word_frequency);

    printf("Word frequency:\n");
    for (int i = 0; i < word_frequency.frequency; i++) {
        print_word_frequency(&word_frequency);
    }

    return 0;
}