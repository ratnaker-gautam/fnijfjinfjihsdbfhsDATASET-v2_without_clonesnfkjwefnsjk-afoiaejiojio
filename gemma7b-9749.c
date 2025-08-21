//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define MAX_WORDS 1000

int main() {
    char text[MAX_WORDS];
    printf("Enter text: ");
    fgets(text, MAX_WORDS, stdin);

    // Convert text to lowercase
    char lower_text[MAX_WORDS];
    strcpy(lower_text, text);
    for (int i = 0; i < MAX_WORDS; i++) {
        lower_text[i] = tolower(lower_text[i]);
    }

    // Create an array of words
    char words[MAX_WORDS][20];
    int word_count = 0;
    char* p = strtok(lower_text, " \t\n");
    while (p) {
        strcpy(words[word_count], p);
        word_count++;
        p = strtok(NULL, " \t\n");
    }

    // Calculate the word frequency
    int word_frequency[MAX_WORDS];
    for (int i = 0; i < word_count; i++) {
        word_frequency[i] = 0;
        for (int j = 0; j < word_count; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                word_frequency[i]++;
            }
        }
    }

    // Identify the spam words
    int spam_words[MAX_WORDS];
    int spam_word_count = 0;
    for (int i = 0; i < word_count; i++) {
        if (word_frequency[i] > 5) {
            spam_words[spam_word_count] = words[i];
            spam_word_count++;
        }
    }

    // Print the spam words
    printf("Spam words: ");
    for (int i = 0; i < spam_word_count; i++) {
        printf("%s ", spam_words[i]);
    }

    return 0;
}