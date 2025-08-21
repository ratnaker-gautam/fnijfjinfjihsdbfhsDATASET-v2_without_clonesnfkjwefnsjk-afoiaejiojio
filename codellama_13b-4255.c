//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: curious
// Word Frequency Counter in a Curious Style
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 16

// Structure to store word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} word_t;

// Function to count the frequency of each word
void count_words(char *str, word_t words[], int *num_words) {
    char *word = strtok(str, " ");
    while (word != NULL) {
        bool found = false;
        for (int i = 0; i < *num_words; i++) {
            if (strcmp(words[i].word, word) == 0) {
                words[i].frequency++;
                found = true;
                break;
            }
        }
        if (!found) {
            strcpy(words[*num_words].word, word);
            words[*num_words].frequency = 1;
            (*num_words)++;
        }
        word = strtok(NULL, " ");
    }
}

// Function to print the results
void print_results(word_t words[], int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main() {
    char str[1024];
    fgets(str, sizeof(str), stdin);
    word_t words[MAX_WORDS];
    int num_words = 0;
    count_words(str, words, &num_words);
    print_results(words, num_words);
    return 0;
}