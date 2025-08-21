//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define WORD_LEN 20

typedef struct {
    char word[WORD_LEN];
    int count;
} WordCount;

int main() {
    char input[MAX_WORDS][WORD_LEN];
    WordCount word_count[MAX_WORDS];
    int num_words = 0;
    int i, j, k;

    // Initialize all word counts to 0
    for (i = 0; i < MAX_WORDS; i++) {
        word_count[i].count = 0;
        strcpy(word_count[i].word, "");
    }

    // Read input from user
    printf("Enter some text to analyze:\n");
    fgets(input[num_words], WORD_LEN, stdin);

    // Loop through input and count word frequencies
    while (input[num_words][0]!= '\0') {
        // Remove leading/trailing whitespace
        input[num_words][strcspn(input[num_words], " \t\n")] = '\0';

        // Convert to lowercase
        for (i = 0; input[num_words][i]!= '\0'; i++) {
            input[num_words][i] = tolower(input[num_words][i]);
        }

        // Check if word is already in array
        for (i = 0; i < num_words; i++) {
            if (strcmp(input[num_words], word_count[i].word) == 0) {
                // Word already exists, increment count
                word_count[i].count++;
                break;
            }
        }

        // If word not found, add it to array
        if (i == num_words) {
            strcpy(word_count[num_words].word, input[num_words]);
            word_count[num_words].count++;
            num_words++;
        }

        // Read next line of input
        fgets(input[num_words], WORD_LEN, stdin);
    }

    // Print word frequencies
    printf("Word frequencies:\n");
    for (i = 0; i < num_words; i++) {
        if (word_count[i].word[0]!= '\0') {
            printf("%s: %d\n", word_count[i].word, word_count[i].count);
        }
    }

    return 0;
}