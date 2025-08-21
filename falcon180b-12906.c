//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void init_word_frequency(WordFrequency* wf) {
    wf->count = 0;
    memset(wf->word, 0, sizeof(wf->word));
}

int compare_words(const void* a, const void* b) {
    const WordFrequency* wf_a = (const WordFrequency*)a;
    const WordFrequency* wf_b = (const WordFrequency*)b;

    return strcmp(wf_a->word, wf_b->word);
}

int main() {
    FILE* input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    WordFrequency words[MAX_WORDS];
    int num_words = 0;

    char line[MAX_WORD_LENGTH];
    while (fgets(line, sizeof(line), input_file)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int word_length = strlen(word);
            if (word_length > 0 && word_length <= MAX_WORD_LENGTH) {
                WordFrequency* wf = &words[num_words];
                init_word_frequency(wf);
                strcpy(wf->word, word);
                num_words++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    qsort(words, num_words, sizeof(WordFrequency), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(input_file);
    return 0;
}