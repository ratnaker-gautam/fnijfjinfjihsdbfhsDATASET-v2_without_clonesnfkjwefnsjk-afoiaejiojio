//Falcon-180B DATASET v1.0 Category: Database querying ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

// Struct to hold word information
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

// Function to split input into words
int split_input(char input[], Word words[]) {
    char *token;
    int i = 0;

    // Split input into words
    token = strtok(input, ",.?!;");
    while (token!= NULL) {
        // Convert word to lowercase and remove punctuation
        int j = 0;
        char word[MAX_WORD_LENGTH];
        while (isalnum(token[j]) || token[j] == '-') {
            word[j] = tolower(token[j]);
            j++;
        }
        word[j] = '\0';

        // Add word to array
        strcpy(words[i].word, word);
        words[i].count = 1;
        i++;

        // Get next word
        token = strtok(NULL, ",.?!;");
    }

    return i;
}

// Function to print word frequency
void print_frequency(Word words[], int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

// Main function
int main() {
    // Initialize variables
    char input[MAX_WORDS * MAX_WORD_LENGTH];
    Word words[MAX_WORDS];
    int num_words = 0;

    // Get input from user
    printf("Enter text to analyze: ");
    fgets(input, MAX_WORDS * MAX_WORD_LENGTH, stdin);

    // Split input into words
    num_words = split_input(input, words);

    // Print word frequency
    printf("Word frequency:\n");
    print_frequency(words, num_words);

    return 0;
}