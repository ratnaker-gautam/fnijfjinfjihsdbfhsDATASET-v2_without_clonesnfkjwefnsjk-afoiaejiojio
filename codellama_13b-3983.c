//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: active
/*
 * C Word Frequency Counter Example Program
 *
 * This program takes a string as input and counts the frequency of each word in it.
 */

#include <stdio.h>
#include <string.h>

#define MAX_WORD_LENGTH 100

// Structure to store word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} Word;

// Function to count the frequency of each word in a given string
void count_frequency(char *str, Word *words) {
    int i, j;
    char *token;

    // Split the string into individual words
    token = strtok(str, " ");

    // Iterate over each word and increment its frequency
    while (token != NULL) {
        for (i = 0; i < MAX_WORD_LENGTH; i++) {
            if (words[i].word[0] == '\0') {
                strcpy(words[i].word, token);
                words[i].frequency = 1;
                break;
            }

            if (strcmp(words[i].word, token) == 0) {
                words[i].frequency++;
                break;
            }
        }

        token = strtok(NULL, " ");
    }
}

// Function to print the frequency of each word
void print_frequency(Word *words) {
    int i;

    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        if (words[i].word[0] != '\0') {
            printf("%s: %d\n", words[i].word, words[i].frequency);
        }
    }
}

int main() {
    char str[1000];
    Word words[MAX_WORD_LENGTH];

    // Initialize the words array
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        words[i].word[0] = '\0';
        words[i].frequency = 0;
    }

    // Get input from the user
    printf("Enter a string: ");
    fgets(str, 1000, stdin);

    // Count the frequency of each word in the string
    count_frequency(str, words);

    // Print the frequency of each word
    print_frequency(words);

    return 0;
}