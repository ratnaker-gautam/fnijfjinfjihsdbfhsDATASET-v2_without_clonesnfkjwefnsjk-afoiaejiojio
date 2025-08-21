//Falcon2-11B DATASET v1.0 Category: Word Frequency Counter ; Style: calm
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to count the frequency of a word in a given string
int count_word_frequency(char* str, char* word) {
    int count = 0;
    int word_length = strlen(word);

    // Iterate through the string
    for (int i = 0; i < strlen(str); i++) {
        // Check if the current character matches the word
        if (strncmp(str + i, word, word_length) == 0) {
            count++;
        }
    }

    return count;
}

// Function to count the frequency of all words in a string
int count_all_word_frequencies(char* str) {
    int word_length = strlen(str);
    int word_frequency[word_length];

    // Initialize all word frequencies to zero
    memset(word_frequency, 0, sizeof(word_frequency));

    // Iterate through the string
    for (int i = 0; i < word_length; i++) {
        // Check if the current character is a space or a punctuation mark
        if (isalpha(str[i])) {
            // Get the word and count its frequency
            char* word = str + i;
            int frequency = count_word_frequency(str, word);

            // Increment the frequency of the word in the array
            word_frequency[i] += frequency;
        }
    }

    return word_frequency[word_length - 1];
}

int main() {
    char str[] = "The quick brown fox jumps over the lazy dog. The lazy dog barks at the fox.";
    int frequency = count_all_word_frequencies(str);

    printf("The frequency of all words in the string is %d.\n", frequency);

    return 0;
}