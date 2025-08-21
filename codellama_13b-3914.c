//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: active
// Word Frequency Counter Example Program
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Define a struct to store word frequency
struct word_freq {
    char *word;
    int count;
};

// Function to count word frequency
void count_word_freq(char *input, struct word_freq *word_freq_arr) {
    int i, j, k;
    char *word;
    int len;

    // Initialize word_freq_arr
    for (i = 0; i < 100; i++) {
        word_freq_arr[i].word = NULL;
        word_freq_arr[i].count = 0;
    }

    // Tokenize input
    word = strtok(input, " ");
    while (word != NULL) {
        len = strlen(word);
        for (i = 0; i < 100; i++) {
            if (word_freq_arr[i].word == NULL) {
                word_freq_arr[i].word = malloc(len + 1);
                strcpy(word_freq_arr[i].word, word);
                word_freq_arr[i].count = 1;
                break;
            } else if (strcmp(word_freq_arr[i].word, word) == 0) {
                word_freq_arr[i].count++;
                break;
            }
        }
        word = strtok(NULL, " ");
    }
}

// Function to sort word frequency array
void sort_word_freq_arr(struct word_freq *word_freq_arr) {
    int i, j, k;
    struct word_freq temp;

    for (i = 0; i < 100; i++) {
        for (j = i + 1; j < 100; j++) {
            if (word_freq_arr[i].count < word_freq_arr[j].count) {
                temp = word_freq_arr[i];
                word_freq_arr[i] = word_freq_arr[j];
                word_freq_arr[j] = temp;
            }
        }
    }
}

// Function to print word frequency array
void print_word_freq_arr(struct word_freq *word_freq_arr) {
    int i;

    for (i = 0; i < 100; i++) {
        if (word_freq_arr[i].word != NULL) {
            printf("%s: %d\n", word_freq_arr[i].word, word_freq_arr[i].count);
        }
    }
}

// Main function
int main(void) {
    char *input = "the quick brown fox jumps over the lazy dog";
    struct word_freq word_freq_arr[100];

    count_word_freq(input, word_freq_arr);
    sort_word_freq_arr(word_freq_arr);
    print_word_freq_arr(word_freq_arr);

    return 0;
}