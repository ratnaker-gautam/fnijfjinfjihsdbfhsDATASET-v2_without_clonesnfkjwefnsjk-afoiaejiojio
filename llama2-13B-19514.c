//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_LENGTH 1000
#define MAX_TERMS 50

// Structure to store the data
typedef struct {
    char *word;
    int frequency;
} word_frequency;

// Function to calculate the frequency of each word in the text
void calculate_frequencies(char *text, word_frequency *frequencies) {
    int i, j, length = strlen(text);
    for (i = 0; i < length; i++) {
        char current = text[i];
        if (current == ' ' || current == '\n' || current == '\t') {
            continue;
        }
        for (j = 0; j < MAX_TERMS; j++) {
            if (frequencies[j].word == NULL) {
                break;
            }
            if (strcmp(frequencies[j].word, current) == 0) {
                frequencies[j].frequency++;
                break;
            }
        }
        if (j == MAX_TERMS) {
            word_frequency new_frequency;
            new_frequency.word = current;
            new_frequency.frequency = 1;
            frequencies[j] = new_frequency;
        }
    }
}

// Function to print the top N frequent words
void print_top_n(word_frequency *frequencies, int n) {
    int i, j, max_frequency = 0;
    for (i = 0; i < MAX_TERMS; i++) {
        if (frequencies[i].frequency > max_frequency) {
            max_frequency = frequencies[i].frequency;
            for (j = 0; j < n; j++) {
                if (frequencies[i].word != NULL) {
                    printf("%s %d\n", frequencies[i].word, frequencies[i].frequency);
                }
            }
        }
    }
}

int main() {
    char text[MAX_LENGTH] = "The quick brown fox jumps over the lazy dog";
    word_frequency frequencies[MAX_TERMS];
    calculate_frequencies(text, frequencies);
    print_top_n(frequencies, 5);
    return 0;
}