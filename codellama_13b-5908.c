//Code Llama-13B DATASET v1.0 Category: Spam Detection System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORDS 100

typedef struct {
    char word[MAX_LINE_LENGTH];
    int count;
} Word;

Word words[MAX_WORDS];

int main() {
    int i, j;
    char line[MAX_LINE_LENGTH];
    char *word;
    int num_words = 0;

    // Initialize the words array
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }

    // Read each line of the input
    while (fgets(line, MAX_LINE_LENGTH, stdin)) {
        // Remove the newline character from the end of the line
        line[strlen(line) - 1] = '\0';

        // Tokenize the line into individual words
        word = strtok(line, " ");
        while (word != NULL) {
            // Check if the word is already in the words array
            for (i = 0; i < num_words; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    // Increment the count for the word
                    words[i].count++;
                    break;
                }
            }

            // If the word is not in the array, add it
            if (i == num_words) {
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }

            // Get the next word
            word = strtok(NULL, " ");
        }
    }

    // Sort the words array by count in descending order
    for (i = 0; i < num_words - 1; i++) {
        for (j = i + 1; j < num_words; j++) {
            if (words[i].count < words[j].count) {
                Word temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print the top 10 words
    for (i = 0; i < 10; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}