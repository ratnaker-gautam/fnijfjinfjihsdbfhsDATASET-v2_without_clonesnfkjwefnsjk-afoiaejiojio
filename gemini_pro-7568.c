//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our trusty word repository, the WordCount array
int WordCount[100000];
int counter = 0;

// A function to compare two strings for our sorting needs
int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    printf("Welcome to the Word Frequency Counter! Let's uncover the secrets in your text...\n");

    // Get the user's input
    char text[100000]; // A spacious canvas for the user's literary masterpiece
    printf("\nPaste your text or type it here (press Enter when done):\n");
    scanf("%[^\n]%*c", text); // Capture every word, including spaces and punctuation

    // Split the text into words and store them in a dynamic array
    char *words[100000]; // An ever-growing list of words
    char *delimiters = " \n\t\r.,:;?!()[]{}<>\""; // The usual suspects for word boundaries
    char *word = strtok(text, delimiters); // The starting word

    while (word != NULL) { // Until we reach the end of the text
        // Convert the word to lowercase for consistency
        char *lowerWord = malloc(strlen(word) + 1); // Create a new string for the lowercase version
        strcpy(lowerWord, word); // Copy the word into the lowercase string
        for (int i = 0; lowerWord[i] != '\0'; i++) { // Loop through each character
            lowerWord[i] = tolower(lowerWord[i]); // Make it lowercase
        }

        // Check if the word is already in our repository
        int found = 0;
        for (int i = 0; i < counter; i++) {
            if (strcmp(lowerWord, words[i]) == 0) {
                WordCount[i]++; // Increment the count for the existing word
                found = 1;
                break;
            }
        }

        // If the word is not found, add it to our repository
        if (!found) {
            words[counter] = lowerWord; // Store the word in the repository
            WordCount[counter] = 1; // Initialize the count to 1
            counter++; // Increment the counter
        }

        // Get the next word
        word = strtok(NULL, delimiters);
    }

    // Sort the words alphabetically for easy presentation
    qsort(words, counter, sizeof(char *), compareWords);

    // Display the word frequency results with style
    printf("\nWord Frequency Count:\n\n");
    for (int i = 0; i < counter; i++) {
        printf("%-20s: %d\n", words[i], WordCount[i]); // Align the results for clarity
    }

    printf("\nThere you have it! Your text analyzed with precision.\n");

    // Clean up our dynamic memory
    for (int i = 0; i < counter; i++) {
        free(words[i]);
    }

    return 0;
}