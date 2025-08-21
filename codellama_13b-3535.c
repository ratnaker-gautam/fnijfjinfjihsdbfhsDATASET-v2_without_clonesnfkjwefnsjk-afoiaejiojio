//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: Claude Shannon
#include <stdio.h>
#include <string.h>

// Structure to hold word frequency information
typedef struct {
    char word[100];
    int frequency;
} WordFrequency;

// Function to calculate word frequency
void wordFrequency(char *text, WordFrequency *wordFreq) {
    int i, j, k;
    char *token;

    // Split the text into individual words
    token = strtok(text, " ,.-");

    // Iterate through each word and update its frequency
    while (token != NULL) {
        for (i = 0; i < 100; i++) {
            if (strcmp(wordFreq[i].word, token) == 0) {
                wordFreq[i].frequency++;
                break;
            }
        }
        token = strtok(NULL, " ,.-");
    }
}

// Function to print the word frequency table
void printWordFrequency(WordFrequency *wordFreq) {
    int i;

    // Print the header
    printf("Word\tFrequency\n");

    // Print the word frequency table
    for (i = 0; i < 100; i++) {
        printf("%s\t%d\n", wordFreq[i].word, wordFreq[i].frequency);
    }
}

int main() {
    char text[1000];
    WordFrequency wordFreq[100];

    // Initialize the word frequency table
    for (int i = 0; i < 100; i++) {
        wordFreq[i].frequency = 0;
    }

    // Read the text from the user
    printf("Enter the text: ");
    fgets(text, 1000, stdin);

    // Calculate the word frequency
    wordFrequency(text, wordFreq);

    // Print the word frequency table
    printWordFrequency(wordFreq);

    return 0;
}