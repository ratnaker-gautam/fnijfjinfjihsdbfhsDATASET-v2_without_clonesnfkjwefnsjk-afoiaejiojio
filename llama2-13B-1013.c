//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: scientific
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the number of unique words in a given sentence
int unique_words(char *sentence) {
    // Step 1: Tokenize the sentence into individual words
    char *tokens[100];
    int i = 0;
    while (sentence[i] != '\0') {
        if (isspace(sentence[i])) {
            continue;
        }
        tokens[i] = &sentence[i];
        i++;
    }

    // Step 2: Remove stop words from the list of tokens
    char *stop_words[] = {"the", "a", "and", "in", "that", "is", "for", "with", "on", "at"};
    int stop_words_count = sizeof(stop_words) / sizeof(char *);
    for (int j = 0; j < stop_words_count; j++) {
        int index = 0;
        for (int k = 0; k < i; k++) {
            if (strcmp(tokens[k], stop_words[j]) == 0) {
                index = k;
                break;
            }
        }
        if (index != -1) {
            // Remove the stop word from the token list
            memmove(tokens + index, tokens + (index + 1), (i - index) * sizeof(char *));
            i -= 1;
        }
    }

    // Step 3: Calculate the number of unique words
    int unique_words = 0;
    for (int k = 0; k < i; k++) {
        char *word = tokens[k];
        int word_length = strlen(word);
        for (int j = k + 1; j < i; j++) {
            if (strcmp(word, tokens[j]) == 0) {
                // This word has already been seen, so increment the count
                unique_words++;
                break;
            }
        }
    }

    return unique_words;
}

int main() {
    char sentence[] = "The quick brown fox jumps over the lazy dog.";
    int word_count = unique_words(sentence);
    printf("There are %d unique words in the sentence.\n", word_count);
    return 0;
}