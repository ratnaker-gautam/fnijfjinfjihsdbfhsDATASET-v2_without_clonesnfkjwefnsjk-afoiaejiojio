//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: genius
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024
#define MAGIC_NUMBER 42

// Declare a struct to store the word and its score
typedef struct {
    char word[MAX_LENGTH];
    int score;
} word_t;

// Declare an array to store all the words
word_t words[100];

// Function to generate a random word
void generate_word() {
    int i, j;
    for (i = 0; i < MAX_LENGTH; i++) {
        words[i].word[j = rand() % (MAX_LENGTH - i)] = 'a' + (rand() % 26);
    }
    words[i].score = MAGIC_NUMBER;
}

// Function to check if a word is correct
int is_correct(char word[MAX_LENGTH]) {
    int i, j;
    for (i = 0; i < MAX_LENGTH; i++) {
        if (word[i] != words[i].word[i]) {
            return 0;
        }
    }
    return 1;
}

// Function to print the words and their scores
void print_words() {
    int i;
    for (i = 0; i < 100; i++) {
        printf("%s: %d\n", words[i].word, words[i].score);
    }
}

int main() {
    srand(time(NULL));

    // Generate 100 random words
    for (int i = 0; i < 100; i++) {
        generate_word();
    }

    // Check the words and print the correct ones
    for (int i = 0; i < 100; i++) {
        if (is_correct(words[i].word)) {
            print_words();
            break;
        }
    }

    return 0;
}