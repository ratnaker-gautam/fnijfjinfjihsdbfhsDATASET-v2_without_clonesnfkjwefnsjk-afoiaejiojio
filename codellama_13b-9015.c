//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: realistic
// Word Frequency Counter Example Program

#include <stdio.h>
#include <string.h>

// Structure to store a word and its frequency
struct word_freq {
    char *word;
    int frequency;
};

// Function to count the frequency of each word in a given text
int count_word_freq(char *text, struct word_freq *words) {
    int i, j;
    int num_words = 0;
    char *word;

    // Tokenize the text into individual words
    word = strtok(text, " ");
    while (word != NULL) {
        // Check if the word is already in the list
        for (i = 0; i < num_words; i++) {
            if (strcmp(word, words[i].word) == 0) {
                // Increment the frequency if the word is already in the list
                words[i].frequency++;
                break;
            }
        }

        // If the word is not in the list, add it to the list
        if (i == num_words) {
            words[num_words].word = word;
            words[num_words].frequency = 1;
            num_words++;
        }

        // Get the next word
        word = strtok(NULL, " ");
    }

    return num_words;
}

// Function to sort the words by frequency
void sort_word_freq(struct word_freq *words, int num_words) {
    int i, j;
    struct word_freq temp;

    // Bubble sort the words by frequency
    for (i = 0; i < num_words - 1; i++) {
        for (j = i + 1; j < num_words; j++) {
            if (words[i].frequency < words[j].frequency) {
                temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

// Function to print the top 10 most frequent words
void print_top_10_words(struct word_freq *words, int num_words) {
    int i;

    // Print the top 10 most frequent words
    for (i = 0; i < 10; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main() {
    // Text to analyze
    char text[] = "The quick brown fox jumps over the lazy dog.";

    // Structure to store the words and their frequencies
    struct word_freq words[100];

    // Count the frequency of each word in the text
    int num_words = count_word_freq(text, words);

    // Sort the words by frequency
    sort_word_freq(words, num_words);

    // Print the top 10 most frequent words
    print_top_10_words(words, num_words);

    return 0;
}