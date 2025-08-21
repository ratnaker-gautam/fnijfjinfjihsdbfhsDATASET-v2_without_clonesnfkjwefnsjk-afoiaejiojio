//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 100

// Structure to store a word and its frequency
typedef struct {
    char *word;
    int frequency;
} word_frequency;

// Function to tokenize a sentence and count its words
void tokenize_sentence(char *sentence, word_frequency *words) {
    char *token = strtok(sentence, " ");
    int i = 0;

    while (token != NULL && i < MAX_WORDS) {
        words[i].word = token;
        words[i].frequency = 1;
        token = strtok(NULL, " ");
        i++;
    }
}

// Function to print the most frequent word in the sentence
void print_most_frequent_word(word_frequency *words, int num_words) {
    int max_frequency = 0;
    char *max_word = NULL;

    for (int i = 0; i < num_words; i++) {
        if (words[i].frequency > max_frequency) {
            max_frequency = words[i].frequency;
            max_word = words[i].word;
        }
    }

    printf("The most frequent word in the sentence is: %s\n", max_word);
}

int main() {
    char sentence[] = "The quick brown fox jumps over the lazy dog";
    word_frequency words[MAX_WORDS];

    // Tokenize the sentence and count its words
    tokenize_sentence(sentence, words);

    // Print the most frequent word
    print_most_frequent_word(words, MAX_WORDS);

    return 0;
}