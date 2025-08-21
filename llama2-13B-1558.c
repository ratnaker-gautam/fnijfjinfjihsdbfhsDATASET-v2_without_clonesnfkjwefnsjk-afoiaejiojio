//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 20
#define MAX_TEXT_LENGTH 1000

// Function to calculate the frequency of a word in a given text
int calculate_frequency(char *text, char *word) {
    int frequency = 0;
    int i = 0;

    while (text[i] != '\0') {
        if (strcmp(text + i, word) == 0) {
            frequency++;
        }
        i++;
    }

    return frequency;
}

// Function to display the statistical analysis of the text
void display_statistics(char *text) {
    char word[MAX_WORD_LENGTH];
    int frequency[MAX_WORD_LENGTH];
    int i = 0;

    // Initialize the frequency array with 0s
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        frequency[i] = 0;
    }

    // Calculate the frequency of each word in the text
    for (i = 0; text[i] != '\0'; i++) {
        if (isalpha(text[i])) {
            // Convert the word to lowercase
            word[0] = tolower(text[i]);
            word[1] = '\0';

            // Calculate the frequency of the word
            frequency[i] = calculate_frequency(text, word);
        }
    }

    // Display the statistical analysis of the text
    printf("Statistical Analysis of Text:\n");
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        if (frequency[i] > 0) {
            printf("%d. %s (%d times)\n", i + 1, word, frequency[i]);
        }
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];
    char word[MAX_WORD_LENGTH];

    // Ask the user for the text to analyze
    printf("Enter a text to analyze (max. 1000 characters): ");
    fgets(text, MAX_TEXT_LENGTH, stdin);

    // Display the statistical analysis of the text
    display_statistics(text);

    return 0;
}