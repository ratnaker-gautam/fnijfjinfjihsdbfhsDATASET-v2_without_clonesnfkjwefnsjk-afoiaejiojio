//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

// Structure to hold the word count information
typedef struct {
    int word_count;
    int char_count;
} word_count_t;

// Function to count the words in a given text
word_count_t count_words(const char *text) {
    // Initialize the word count structure with zeroes
    word_count_t wc;
    wc.word_count = 0;
    wc.char_count = 0;

    // Recursively count the words in the text
    count_words_recursive(text, &wc);

    return wc;
}

// Recursive function to count the words in a given text
void count_words_recursive(const char *text, word_count_t *wc) {
    // If the text is empty, return
    if (*text == '\0') {
        return;
    }

    // Count the number of words in the text
    int word_count = 0;
    for (int i = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            word_count++;
        }
    }

    // Add the word count to the word count structure
    wc->word_count += word_count;

    // Recursively count the words in the remaining text
    count_words_recursive(text + 1, wc);
}

int main() {
    // Test text
    const char *text = "Hello, world! How are you today?";

    // Count the words in the text
    word_count_t wc = count_words(text);

    // Print the word count information
    printf("Word Count:\n");
    printf("  Total Words: %d\n", wc.word_count);
    printf("  Total Characters: %d\n", wc.char_count);

    return 0;
}