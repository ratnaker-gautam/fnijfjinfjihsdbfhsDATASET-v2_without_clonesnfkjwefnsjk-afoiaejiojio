//Falcon2-11B DATASET v1.0 Category: Spam Detection System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to check if a word is a spam word
int isSpamWord(char* word) {
    int i;
    for (i = 0; i < strlen(word); i++) {
        if (!isalnum(word[i])) {
            return 0; // Not a valid word
        }
    }
    return 1; // Valid word
}

// Function to check if a sentence is a spam message
int isSpamSentence(char* sentence) {
    int i;
    for (i = 0; i < strlen(sentence); i++) {
        if (isSpamWord(sentence + i)) {
            return 0; // Found a spam word
        }
    }
    return 1; // No spam words found
}

// Function to check if a message is spam or not
int isSpamMessage(char* message) {
    int i;
    for (i = 0; i < strlen(message); i++) {
        if (isSpamSentence(message + i)) {
            return 0; // Found a spam sentence
        }
    }
    return 1; // No spam sentences found
}

// Function to print the result
void printResult(int result) {
    if (result == 0) {
        printf("Spam detected!\n");
    } else {
        printf("No spam detected.\n");
    }
}

// Main function
int main() {
    char message[100];
    printf("Enter a message: ");
    fgets(message, sizeof(message), stdin);

    // Remove the newline character at the end of the message
    message[strcspn(message, "\n")] = '\0';

    // Check if the message is spam or not
    int result = isSpamMessage(message);

    // Print the result
    printResult(result);

    return 0;
}