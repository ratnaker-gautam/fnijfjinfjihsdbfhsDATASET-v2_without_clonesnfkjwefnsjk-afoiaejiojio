//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to split a string into words
char **split_words(char *str) {
    // Allocate an array of pointers to words
    char **words = malloc(sizeof(char *) * 100);

    // Initialize the word count
    int word_count = 0;

    // Tokenize the string
    char *word = strtok(str, " ");
    while (word != NULL) {
        // Add the word to the array
        words[word_count] = word;
        word_count++;

        // Get the next word
        word = strtok(NULL, " ");
    }

    // Resize the array to the correct size
    words = realloc(words, sizeof(char *) * word_count);

    // Return the array of words
    return words;
}

// Function to calculate the frequency of words in a string
int *calculate_frequencies(char **words, int word_count) {
    // Allocate an array to store the frequencies
    int *frequencies = malloc(sizeof(int) * word_count);

    // Initialize the frequencies to 0
    for (int i = 0; i < word_count; i++) {
        frequencies[i] = 0;
    }

    // Calculate the frequencies of the words
    for (int i = 0; i < word_count; i++) {
        for (int j = 0; j < word_count; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                frequencies[i]++;
            }
        }
    }

    // Return the array of frequencies
    return frequencies;
}

// Function to sort the words by frequency
void sort_words_by_frequency(char **words, int *frequencies, int word_count) {
    // Sort the words and frequencies by frequency
    for (int i = 0; i < word_count; i++) {
        for (int j = i + 1; j < word_count; j++) {
            if (frequencies[i] < frequencies[j]) {
                // Swap the words
                char *temp = words[i];
                words[i] = words[j];
                words[j] = temp;

                // Swap the frequencies
                int temp_freq = frequencies[i];
                frequencies[i] = frequencies[j];
                frequencies[j] = temp_freq;
            }
        }
    }
}

// Function to print the summary
void print_summary(char **words, int *frequencies, int word_count, int summary_length) {
    // Print the summary
    printf("Summary:\n");
    for (int i = 0; i < summary_length; i++) {
        printf("%s (%d)\n", words[i], frequencies[i]);
    }
}

int main() {
    // Get the input text
    char text[] = "This is a sample text to be summarized. This text contains multiple sentences and words. The goal of the summarizer is to extract the most important words from the text and present them in a concise and informative summary.";

    // Split the text into words
    char **words = split_words(text);

    // Calculate the frequency of each word
    int *frequencies = calculate_frequencies(words, strlen(words));

    // Sort the words by frequency
    sort_words_by_frequency(words, frequencies, strlen(words));

    // Print the summary
    print_summary(words, frequencies, strlen(words), 5);

    return 0;
}