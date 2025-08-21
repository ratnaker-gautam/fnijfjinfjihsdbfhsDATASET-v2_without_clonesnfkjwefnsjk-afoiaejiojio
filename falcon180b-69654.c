//Falcon-180B DATASET v1.0 Category: Text processing ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

struct word_frequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compare_words(const void *a, const void *b) {
    const struct word_frequency *word_a = a;
    const struct word_frequency *word_b = b;

    return strcmp(word_a->word, word_b->word);
}

void process_text(char *text, struct word_frequency *word_frequency_table, int num_words) {
    char *word = strtok(text, ",.?!;:");

    while (word!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(word, word_frequency_table[i].word) == 0) {
                word_frequency_table[i].frequency++;
                break;
            }
        }

        if (i == num_words) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Maximum number of words (%d) reached.\n", MAX_WORDS);
                exit(1);
            }

            strncpy(word_frequency_table[num_words].word, word, MAX_WORD_LENGTH);
            word_frequency_table[num_words].frequency = 1;
            num_words++;
        }

        word = strtok(NULL, ",.?!;:");
    }
}

void display_word_frequencies(struct word_frequency *word_frequency_table, int num_words) {
    qsort(word_frequency_table, num_words, sizeof(struct word_frequency), compare_words);

    printf("Word frequencies:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_frequency_table[i].word, word_frequency_table[i].frequency);
    }
}

int main() {
    char text[1000000];
    printf("Enter text to process:\n");
    fgets(text, sizeof(text), stdin);

    int num_words = 0;
    struct word_frequency *word_frequency_table = malloc(sizeof(struct word_frequency) * MAX_WORDS);

    process_text(text, word_frequency_table, num_words);

    display_word_frequencies(word_frequency_table, num_words);

    free(word_frequency_table);

    return 0;
}