//LLAMA2-13B DATASET v1.0 Category: Game ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100
#define MAX_WORD_LENGTH 20

// Define a struct to hold a word and its frequency
typedef struct {
    char *word;
    int frequency;
} word_t;

// Define an array to store all the words
word_t words[100];

// Function to get a word from the user
void get_word(void) {
    char word[MAX_WORD_LENGTH];
    printf("Enter a word: ");
    fgets(word, MAX_WORD_LENGTH, stdin);
    word[strcspn(word, "\n")] = 0; // Remove the newline character
    words[0] = (word_t) { word, 1 }; // Add the word to the array
}

// Function to print the most common word
void print_most_common(void) {
    int max_frequency = 0;
    char *most_common_word = NULL;
    for (int i = 0; i < 100; i++) {
        if (words[i].frequency > max_frequency) {
            max_frequency = words[i].frequency;
            most_common_word = words[i].word;
        }
    }
    printf("The most common word is: %s\n", most_common_word);
}

// Function to print all the words and their frequencies
void print_all(void) {
    for (int i = 0; i < 100; i++) {
        printf("%d. %s (%d)\n", i + 1, words[i].word, words[i].frequency);
    }
}

int main(void) {
    srand(time(NULL)); // Seed the random number generator
    for (int i = 0; i < 100; i++) {
        get_word(); // Get a word from the user
    }
    print_most_common(); // Print the most common word
    print_all(); // Print all the words and their frequencies
    return 0;
}