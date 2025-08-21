//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

// Function to count the number of words in a string
int count_words(char* str) {
    int count = 0;
    bool in_word = false;

    // Iterate over each character in the string
    for (int i = 0; str[i]!= '\0'; i++) {
        // Check if the character is a letter
        if (isalpha(str[i])) {
            // If we're not already in a word, start a new one
            if (!in_word) {
                in_word = true;
            }
        } else {
            // If we're in a word, end it and increment the count
            if (in_word) {
                in_word = false;
                count++;
            }
        }
    }

    // If we ended on a word, increment the count
    if (in_word) {
        count++;
    }

    return count;
}

int main() {
    char input[1000];

    // Prompt the user to enter a string
    printf("Enter a string: ");
    fgets(input, sizeof(input), stdin);

    // Remove the newline character from the end of the string
    input[strcspn(input, "\n")] = '\0';

    // Count the number of words in the string
    int word_count = count_words(input);

    // Print the word count
    printf("The string contains %d words.\n", word_count);

    return 0;
}