//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

// Function prototypes
void count_words(char *sentence, int *word_count);
bool is_word(char *word);

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    int word_count = 0;

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Remove trailing newline character
    sentence[strcspn(sentence, "\n")] = '\0';

    // Count the number of words in the sentence
    count_words(sentence, &word_count);

    printf("The sentence '%s' contains %d words.\n", sentence, word_count);

    return 0;
}

// Count the number of words in a sentence
void count_words(char *sentence, int *word_count) {
    char *word = strtok(sentence, " ");
    while (word!= NULL) {
        if (is_word(word)) {
            (*word_count)++;
        }
        word = strtok(NULL, " ");
    }
}

// Check if a word is a valid word (contains only letters)
bool is_word(char *word) {
    for (int i = 0; i < strlen(word); i++) {
        if (!isalpha(word[i])) {
            return false;
        }
    }
    return true;
}