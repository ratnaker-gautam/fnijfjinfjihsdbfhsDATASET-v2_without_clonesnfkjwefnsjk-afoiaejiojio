//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store the word and its frequency
struct WordFrequency {
    char word[100];
    int frequency;
};

// Function to sort the words based on their frequency
int compare(const void* a, const void* b) {
    struct WordFrequency* word1 = (struct WordFrequency*)a;
    struct WordFrequency* word2 = (struct WordFrequency*)b;
    return word2->frequency - word1->frequency;
}

int main() {
    // Input the sentence from the user
    char sentence[1000];
    printf("Enter a sentence: ");
    fgets(sentence, 1000, stdin);

    // Initialize the frequency of each word to 0
    struct WordFrequency words[100];
    for (int i = 0; i < 100; i++) {
        words[i].frequency = 0;
    }

    // Split the sentence into individual words
    char* token = strtok(sentence, " ,.?!:;");
    while (token != NULL) {
        // Check if the word is already present in the array
        int found = 0;
        for (int i = 0; i < 100; i++) {
            if (strcmp(token, words[i].word) == 0) {
                found = 1;
                words[i].frequency++;
                break;
            }
        }

        // If the word is not present, add it to the array
        if (!found) {
            strcpy(words[100].word, token);
            words[100].frequency = 1;
            printf("Word %s added with frequency %d\n", words[100].word, words[100].frequency);
        }

        token = strtok(NULL, " ,.?!:;");
    }

    // Sort the words based on their frequency
    qsort(words, 100, sizeof(struct WordFrequency), compare);

    // Print the top 10 words with their frequency
    printf("Top 10 words with their frequency:\n");
    for (int i = 0; i < 10; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}