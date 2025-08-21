//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

// Define a structure to hold the text data
typedef struct {
    char *text;
    size_t length;
} text_t;

// Function to generate a random word from a given text
text_t *get_random_word(text_t *text) {
    size_t random_index = (size_t)rand() % text->length;
    char *word = text->text + random_index;
    return (text_t *)word;
}

// Function to print the text with random words highlighted
void highlight_random_words(text_t *text) {
    size_t i, j;
    char *word;

    // Loop through the text and highlight each random word
    for (i = 0; i < text->length; i++) {
        word = text->text + i;
        if (*word == ' ') {
            // Check if the current word is a random word
            if (get_random_word(text) == word) {
                // Highlight the word by printing it in bold
                printf("%s%s%s", "\033[1m", word, "\033[0m");
            } else {
                // Print the word normally
                printf("%s", word);
            }
        } else {
            // Print the word normally
            printf("%s", word);
        }
    }
}

int main() {
    text_t text = {
        .text = "The quick brown fox jumps over the lazy dog.",
        .length = sizeof("The quick brown fox jumps over the lazy dog.") - 1
    };

    // Generate a random word from the text
    text_t *random_word = get_random_word(&text);

    // Print the text with the random word highlighted
    highlight_random_words(&text);

    return 0;
}