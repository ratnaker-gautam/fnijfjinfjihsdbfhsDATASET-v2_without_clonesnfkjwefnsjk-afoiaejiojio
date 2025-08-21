//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

// Function prototypes
void to_lowercase(char *str);
int find_word(WordFrequency *words, int num_words, const char *word);
void insert_or_increment(WordFrequency *words, int *num_words, const char *word);
void sort_words(WordFrequency *words, int num_words);
void print_word_frequencies(WordFrequency *words, int num_words);

int main(void) {
    char input_string[10000];
    WordFrequency words[MAX_WORDS];
    int num_words = 0;

    printf("Enter text (press CTRL+D to end):\n");
    
    // Read input until EOF (CTRL+D)
    while (fgets(input_string, sizeof(input_string), stdin)) {
        char *token = strtok(input_string, " \n");
        
        // Parse words from the input
        while (token != NULL) {
            to_lowercase(token);
            insert_or_increment(words, &num_words, token);
            token = strtok(NULL, " \n");
        }
    }

    // Sort words by frequency
    sort_words(words, num_words);
    printf("\nWord Frequency Count:\n");
    print_word_frequencies(words, num_words);

    return 0;
}

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Function to find a word in the array of word frequencies
int find_word(WordFrequency *words, int num_words, const char *word) {
    for (int i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return i; // Return index of the found word
        }
    }
    return -1; // Word not found
}

// Function to insert a word into the list or increment its count
void insert_or_increment(WordFrequency *words, int *num_words, const char *word) {
    int index = find_word(words, *num_words, word);
    if (index != -1) {
        words[index].count++;
    } else {
        // Insert new word
        strcpy(words[*num_words].word, word);
        words[*num_words].count = 1;
        (*num_words)++;
    }
}

// Function to sort the words by their frequency using a simple bubble sort
void sort_words(WordFrequency *words, int num_words) {
    for (int i = 0; i < num_words - 1; i++) {
        for (int j = 0; j < num_words - i - 1; j++) {
            if (words[j].count < words[j + 1].count) {
                WordFrequency temp = words[j];
                words[j] = words[j + 1];
                words[j + 1] = temp;
            }
        }
    }
}

// Function to print the list of words and their frequencies
void print_word_frequencies(WordFrequency *words, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}