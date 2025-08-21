//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to reverse a string
void reverse_string(char *str) {
    int i, j;
    char temp;

    // Reverse the string by swapping each character
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to capitalize each word in a sentence
void capitalize_words(char *str) {
    int i, j;
    char word[100];

    // Initialize word to empty
    word[0] = '\0';

    // Loop through each character in the sentence
    for (i = 0; str[i] != '\0'; i++) {
        // Check if the current character is a space
        if (str[i] == ' ') {
            // If it is, then start a new word
            strcpy(word, str + i);
            // Capitalize the word
            for (j = 0; word[j] != '\0'; j++) {
                word[j] = toupper(word[j]);
            }
            // Append the capitalized word to the result string
            strcat(str, word);
        }
    }
}

int main() {
    char str[100];

    // Ask the user for a sentence
    printf("Enter a sentence: ");
    fgets(str, 100, stdin);

    // Capitalize each word in the sentence
    capitalize_words(str);

    // Reverse the sentence
    reverse_string(str);

    // Print the result
    printf("The capitalized and reversed sentence is: %s\n", str);

    return 0;
}