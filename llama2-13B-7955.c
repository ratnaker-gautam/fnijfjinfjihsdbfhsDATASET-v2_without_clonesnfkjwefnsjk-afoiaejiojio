//LLAMA2-13B DATASET v1.0 Category: Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 50

// Structure to hold a word and its frequency
typedef struct {
    char *word;
    int frequency;
} word_frequency;

// Function to count the frequency of each word in a sentence
void count_word_frequencies(char *sentence) {
    word_frequency *frequencies;
    int i, j, word_length;

    frequencies = calloc(MAX_WORD_LENGTH, sizeof(word_frequency));

    for (i = 0; sentence[i] != '\0'; i++) {
        // Check if the current character is a word boundary
        if (isspace(sentence[i]) || sentence[i] == '.' || sentence[i] == '!' || sentence[i] == '?' || sentence[i] == '(' || sentence[i] == ')') {
            // If it is, increment the frequency of the previous word
            if (i > 0) {
                word_length = strcspn(sentence + i - 1, " \t\r\n");
                frequencies[i - 1].frequency++;
            }
        }
    }

    // Print the word frequencies
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        if (frequencies[i].frequency > 0) {
            printf("%d: %s\n", frequencies[i].frequency, frequencies[i].word);
        }
    }

    free(frequencies);
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    int random_word_index;

    // Generate a random sentence
    for (int i = 0; i < MAX_SENTENCE_LENGTH; i++) {
        sentence[i] = 'a' + (rand() % 26);
    }

    // Count the word frequencies
    count_word_frequencies(sentence);

    // Generate a random word index
    random_word_index = rand() % MAX_WORD_LENGTH;

    // Print the most frequent word
    if (random_word_index != -1) {
        printf("The most frequent word is: %s\n", sentence + random_word_index * (strcspn(sentence + random_word_index, " \t\r\n") + 1));
    }

    return 0;
}