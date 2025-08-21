//Falcon2-11B DATASET v1.0 Category: Word Frequency Counter ; Style: statistical
#include <stdio.h>
#include <string.h>

// Function to count the frequency of a word in a text
int count_word_frequency(const char* text, const char* word) {
    int word_length = strlen(word);
    int i = 0;

    // Loop through each character in the text
    while (text[i]!= '\0') {
        if (strncmp(text + i, word, word_length) == 0) {
            // Found the word, increment the frequency
            return i;
        }

        i++;
    }

    return -1;
}

// Function to count the frequency of all words in a text
int count_all_word_frequencies(const char* text) {
    int i = 0;
    int word_length = 0;
    int word_frequency[256];

    // Loop through each character in the text
    while (text[i]!= '\0') {
        word_length++;
        i++;
    }

    i = 0;
    while (i < word_length) {
        int frequency = count_word_frequency(text, text + i);
        if (frequency == -1) {
            // Word not found, set frequency to 0
            word_frequency[i] = 0;
        } else {
            // Word found, increment frequency
            word_frequency[i] = frequency;
        }

        i++;
    }

    return i;
}

int main() {
    const char* text = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Donec varius dui vel mauris vestibulum, a venenatis lacus bibendum. Pellentesque at justo ac diam pharetra faucibus. Sed hendrerit tincidunt tellus, ut ultricies nisl consectetur at. Mauris vitae tortor ac purus tempor vehicula.";

    int word_frequency = count_all_word_frequencies(text);
    printf("Total word frequencies: %d\n", word_frequency);

    return 0;
}