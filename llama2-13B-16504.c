//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1024
#define MIN_LENGTH 10

int main() {
    char *wordlist[10];
    int i, j, k;
    int length;
    char random_word[10];

    // Generate a list of 10 random words
    for (i = 0; i < 10; i++) {
        wordlist[i] = malloc(MAX_LENGTH * sizeof(char));
        length = rand() % (MAX_LENGTH - MIN_LENGTH) + MIN_LENGTH;
        for (j = 0; j < length; j++) {
            random_word[j] = 'a' + (rand() % 26);
        }
        strcpy(wordlist[i], random_word);
    }

    // Shuffle the list of words
    for (i = 0; i < 10; i++) {
        for (j = i + 1; j < 10; j++) {
            k = rand() % 10;
            swap(wordlist[i], wordlist[k]);
        }
    }

    // Print the list of words in a random order
    for (i = 0; i < 10; i++) {
        printf("%s\n", wordlist[i]);
    }

    // Free the memory allocated for the word list
    for (i = 0; i < 10; i++) {
        free(wordlist[i]);
    }

    return 0;
}

// Swap two words in the word list
void swap(char *word1, char *word2) {
    char temp[10];
    strcpy(temp, word1);
    strcpy(word1, word2);
    strcpy(word2, temp);
}