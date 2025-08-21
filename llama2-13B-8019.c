//LLAMA2-13B DATASET v1.0 Category: Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_LENGTH 20
#define MIN_WORD_LENGTH 3

// Define a struct to store a word and its frequency
typedef struct word {
    char *word;
    int frequency;
} Word;

// Define an array to store all words
Word words[100];

// Function to read words from the user
void get_words(void) {
    int i = 0;
    char word[MAX_WORD_LENGTH];

    while (1) {
        printf("Enter a word (type 'done' to finish): ");
        fgets(word, MAX_WORD_LENGTH, stdin);

        // Check if the word is valid
        if (word[0] == '\0' || strlen(word) < MIN_WORD_LENGTH || strlen(word) > MAX_WORD_LENGTH) {
            continue;
        }

        // Add the word to the array
        words[i].word = word;
        words[i].frequency = 1;
        i++;

        // Check if the array is full
        if (i == 100) {
            break;
        }
    }
}

// Function to print the most frequent word
void print_most_frequent(void) {
    Word *most_frequent = NULL;
    int max_frequency = 0;

    for (int i = 0; i < 100; i++) {
        if (words[i].frequency > max_frequency) {
            max_frequency = words[i].frequency;
            most_frequent = &words[i];
        }
    }

    printf("The most frequent word is: %s\n", most_frequent->word);
}

int main(void) {
    srand(time(NULL));

    // Call the function to read words
    get_words();

    // Print the most frequent word
    print_most_frequent();

    return 0;
}