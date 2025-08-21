//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum length of a word
#define MAX_WORD_LENGTH 100

// Define the maximum number of words to store
#define MAX_WORDS 1000

// Define the data structure to store the words
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

// Function to split a string into words
void splitString(char* string, WordFrequency* words) {
    char* token = strtok(string, " ");
    int count = 0;

    while (token!= NULL) {
        if (count >= MAX_WORDS) {
            break;
        }

        // Convert the token to lowercase
        for (int i = 0; i < strlen(token); i++) {
            token[i] = tolower(token[i]);
        }

        // Check if the token is already stored
        int found = 0;
        for (int i = 0; i < count; i++) {
            if (strcmp(words[i].word, token) == 0) {
                words[i].frequency++;
                found = 1;
                break;
            }
        }

        // If the token is not found, store it
        if (!found) {
            strcpy(words[count].word, token);
            words[count].frequency = 1;
            count++;
        }

        token = strtok(NULL, " ");
    }
}

// Function to display the word frequencies
void displayFrequencies(WordFrequency* words, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

// Main function
int main() {
    char input[1000];
    WordFrequency words[MAX_WORDS];
    int count = 0;

    // Read input from the user
    printf("Enter a string: ");
    fgets(input, sizeof(input), stdin);

    // Split the input string into words
    splitString(input, words);

    // Display the word frequencies
    printf("Word frequencies:\n");
    displayFrequencies(words, count);

    return 0;
}