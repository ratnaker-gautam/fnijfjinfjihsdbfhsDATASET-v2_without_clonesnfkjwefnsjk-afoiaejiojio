//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 20
#define MAX_LINES 100

// Structure to store word and its frequency
typedef struct {
    char *word;
    int frequency;
} word_frequency;

// Function to count words in a string
int count_words(char *string) {
    int i, j, frequency = 0;
    word_frequency *words = calloc(MAX_WORD_LENGTH, sizeof(word_frequency));

    // Tokenize the input string
    for (i = 0; string[i] != '\0'; i++) {
        if (string[i] == ' ' || string[i] == '\n') {
            // Check if current token is a word
            for (j = i + 1; j < strlen(string) && string[j] != ' ' && string[j] != '\n'; j++) {
                // Add word to frequency list
                if (words[j - i].word == NULL) {
                    words[j - i].word = calloc(1, strlen(string + i) + 1);
                    strcpy(words[j - i].word, string + i);
                    words[j - i].frequency = 1;
                } else {
                    words[j - i].frequency++;
                }
            }
        }
    }

    // Print word frequencies
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        if (words[i].word != NULL) {
            printf("%d. %s\n", words[i].frequency, words[i].word);
        }
    }

    return 0;
}

int main() {
    char string[] = "Hello world! How are you? I am fine, thank you. How is your day going?";
    count_words(string);
    return 0;
}