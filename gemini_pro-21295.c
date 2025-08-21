//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_LENGTH 100

int main() {
    // Get the input text
    char text[10000];
    printf("Enter the text to be summarized:\n");
    fgets(text, sizeof(text), stdin);

    // Tokenize the text into words
    char words[MAX_WORDS][MAX_LENGTH];
    int num_words = 0;
    char *token = strtok(text, " ");
    while (token != NULL) {
        strcpy(words[num_words], token);
        num_words++;
        token = strtok(NULL, " ");
    }

    // Count the frequency of each word
    int frequencies[MAX_WORDS];
    for (int i = 0; i < num_words; i++) {
        frequencies[i] = 0;
        for (int j = 0; j < num_words; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                frequencies[i]++;
            }
        }
    }

    // Find the most frequent words
    int max_frequency = 0;
    for (int i = 0; i < num_words; i++) {
        if (frequencies[i] > max_frequency) {
            max_frequency = frequencies[i];
        }
    }

    // Print the summary
    printf("Summary:\n");
    for (int i = 0; i < num_words; i++) {
        if (frequencies[i] == max_frequency) {
            printf("%s ", words[i]);
        }
    }
    printf("\n");

    return 0;
}