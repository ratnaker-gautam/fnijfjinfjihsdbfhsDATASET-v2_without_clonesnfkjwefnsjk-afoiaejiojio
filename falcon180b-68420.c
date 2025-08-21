//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to count the number of words in a string
int countWords(char *str) {
    int count = 0;
    char *ptr = strtok(str, " ");
    while (ptr!= NULL) {
        count++;
        ptr = strtok(NULL, " ");
    }
    return count;
}

// Function to count the number of characters in a string
int countChars(char *str) {
    int count = 0;
    while (*str) {
        count++;
        str++;
    }
    return count;
}

// Function to count the number of sentences in a string
int countSentences(char *str) {
    int count = 0;
    char *ptr = str;
    while (*ptr) {
        if (*ptr == '.' || *ptr == '!' || *ptr == '?') {
            count++;
        }
        ptr++;
    }
    return count;
}

int main() {
    char input[1000];

    // Prompt user for input
    printf("Enter the text to count words, characters, and sentences: ");
    fgets(input, sizeof(input), stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Count the number of words, characters, and sentences
    int numWords = countWords(input);
    int numChars = countChars(input);
    int numSentences = countSentences(input);

    // Print the results
    printf("Number of words: %d\n", numWords);
    printf("Number of characters: %d\n", numChars);
    printf("Number of sentences: %d\n", numSentences);

    return 0;
}