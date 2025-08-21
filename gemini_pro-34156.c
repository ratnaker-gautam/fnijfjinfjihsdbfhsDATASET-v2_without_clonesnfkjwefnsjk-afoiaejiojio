//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum number of words to be counted
#define MAX_WORDS 1000

// Define the maximum length of a word
#define MAX_WORD_LENGTH 256

// Define the structure of a word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} Word;

// Define the structure of the word frequency counter
typedef struct {
    Word words[MAX_WORDS];
    int word_count;
} WordFrequencyCounter;

// Function to initialize the word frequency counter
void init_word_frequency_counter(WordFrequencyCounter *counter) {
    counter->word_count = 0;
}

// Function to add a word to the word frequency counter
void add_word_to_word_frequency_counter(WordFrequencyCounter *counter, const char *word) {
    int i;

    // Check if the word is already in the counter
    for (i = 0; i < counter->word_count; i++) {
        if (strcmp(counter->words[i].word, word) == 0) {
            counter->words[i].frequency++;
            return;
        }
    }

    // If the word is not in the counter, add it
    if (counter->word_count < MAX_WORDS) {
        strcpy(counter->words[counter->word_count].word, word);
        counter->words[counter->word_count].frequency = 1;
        counter->word_count++;
    }
}

// Function to print the word frequency counter
void print_word_frequency_counter(WordFrequencyCounter *counter) {
    int i;

    for (i = 0; i < counter->word_count; i++) {
        printf("%s: %d\n", counter->words[i].word, counter->words[i].frequency);
    }
}

// Function to free the memory allocated by the word frequency counter
void free_word_frequency_counter(WordFrequencyCounter *counter) {
    // No need to free the memory allocated by the words, since it is statically allocated
}

// Main function
int main(int argc, char **argv) {
    WordFrequencyCounter counter;
    char buffer[1024];
    char *word;

    // Initialize the word frequency counter
    init_word_frequency_counter(&counter);

    // Read the input file
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        // Tokenize the input file into words
        word = strtok(buffer, " ,.-!?;:\n");
        while (word != NULL) {
            // Convert the word to lowercase
            for (int i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }

            // Add the word to the word frequency counter
            add_word_to_word_frequency_counter(&counter, word);

            // Get the next word
            word = strtok(NULL, " ,.-!?;:\n");
        }
    }

    // Print the word frequency counter
    print_word_frequency_counter(&counter);

    // Free the memory allocated by the word frequency counter
    free_word_frequency_counter(&counter);

    return 0;
}