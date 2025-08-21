//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: future-proof
/*
 * Word Frequency Counter in a future-proof style
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

// Define a struct to store word frequency
typedef struct {
    char *word;
    uint32_t frequency;
} word_freq_t;

// Define a function to compare two word frequencies
bool cmp_word_freq(const void *a, const void *b) {
    word_freq_t *af = (word_freq_t *)a;
    word_freq_t *bf = (word_freq_t *)b;
    return af->frequency > bf->frequency;
}

// Define a function to get word frequency
void get_word_freq(char *str, word_freq_t *word_freq) {
    char *token = strtok(str, " ");
    while (token != NULL) {
        bool found = false;
        for (int i = 0; i < word_freq->frequency; i++) {
            if (strcmp(word_freq[i].word, token) == 0) {
                word_freq[i].frequency++;
                found = true;
                break;
            }
        }
        if (!found) {
            word_freq[word_freq->frequency].word = token;
            word_freq[word_freq->frequency].frequency = 1;
            word_freq->frequency++;
        }
        token = strtok(NULL, " ");
    }
}

// Define a function to print word frequencies
void print_word_freq(word_freq_t *word_freq, int size) {
    qsort(word_freq, size, sizeof(word_freq_t), cmp_word_freq);
    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", word_freq[i].word, word_freq[i].frequency);
    }
}

int main() {
    char str[1000];
    word_freq_t word_freq[100];
    memset(word_freq, 0, sizeof(word_freq));

    printf("Enter a string: ");
    fgets(str, 1000, stdin);
    get_word_freq(str, word_freq);
    print_word_freq(word_freq, 100);

    return 0;
}