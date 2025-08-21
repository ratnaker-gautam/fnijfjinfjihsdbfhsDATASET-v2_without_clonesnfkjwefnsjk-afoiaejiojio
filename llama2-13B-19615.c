//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024
#define CHAR_COUNT 10

// Function to generate a random word
void generate_word(char *word) {
    srand(time(NULL));
    int i;
    for (i = 0; i < CHAR_COUNT; i++) {
        word[i] = 'a' + (rand() % 26);
    }
    word[CHAR_COUNT] = '\0';
}

// Function to reverse a string
void reverse_string(char *str) {
    int i, j;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

int main() {
    char word[MAX_LENGTH];
    char sentence[MAX_LENGTH];
    int count = 0;

    // Generate a random word
    generate_word(word);

    // Reverse the word
    reverse_string(word);

    // Print the word
    printf("Word: %s\n", word);

    // Generate a sentence
    sprintf(sentence, "The quick brown fox jumps over the lazy dog.");

    // Reverse the sentence
    reverse_string(sentence);

    // Print the sentence
    printf("Sentence: %s\n", sentence);

    // Generate 10 words and reverse them
    for (int i = 0; i < 10; i++) {
        generate_word(word);
        reverse_string(word);
        printf("Word %d: %s\n", i + 1, word);
    }

    return 0;
}