//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Function to count the number of words in a string
int countWords(char* str) {
    int count = 0;
    bool inWord = false;
    char* wordStart = NULL;

    // Iterate over each character in the string
    for (int i = 0; str[i]!= '\0'; i++) {
        char c = tolower(str[i]);

        // Check if the character is a letter
        if (isalpha(c)) {
            // If we're not already in a word, start a new one
            if (!inWord) {
                inWord = true;
                wordStart = &str[i];
            }
        } else {
            // If we're in a word, we've reached the end of it
            if (inWord) {
                inWord = false;
                // Increment the word count
                count++;
            }
        }
    }

    // Check if the last word ended at the end of the string
    if (inWord && wordStart!= NULL) {
        count++;
    }

    return count;
}

int main() {
    char input[1000];

    // Prompt the user for input
    printf("Enter a string to count the number of words: ");
    fgets(input, sizeof(input), stdin);

    // Remove the newline character from the input
    input[strcspn(input, "\n")] = '\0';

    // Count the number of words in the input
    int wordCount = countWords(input);

    // Print the word count
    printf("The input string contains %d words.\n", wordCount);

    return 0;
}