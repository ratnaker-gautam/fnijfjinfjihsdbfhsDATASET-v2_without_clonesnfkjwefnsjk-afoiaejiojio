//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100

// Function to count words in a string
int countWords(char *str) {
    int count = 0;
    char *word;
    char *nextWord;

    word = strtok(str, " ");
    while (word!= NULL) {
        count++;
        nextWord = strtok(NULL, " ");
        word = nextWord;
    }

    return count;
}

// Function to remove punctuation from a string
void removePunctuation(char *str) {
    int i = 0;
    int j = 0;

    while (str[i]!= '\0') {
        if (!isspace(str[i]) &&!ispunct(str[i])) {
            str[j] = tolower(str[i]);
            j++;
        }
        i++;
    }

    str[j] = '\0';
}

int main() {
    char *inputStr;
    int wordCount;

    // Allocate memory for input string
    inputStr = (char *) malloc(MAX_WORD_LENGTH * sizeof(char));
    if (inputStr == NULL) {
        printf("Error: Memory allocation failed.\n");
        return 1;
    }

    // Prompt user to enter a string
    printf("Enter a string: ");
    fgets(inputStr, MAX_WORD_LENGTH, stdin);

    // Remove leading/trailing white spaces
    inputStr[strcspn(inputStr, "\n")] = '\0';

    // Remove punctuation and convert to lowercase
    removePunctuation(inputStr);

    // Count words in the string
    wordCount = countWords(inputStr);

    // Print the word count
    printf("Total number of words: %d\n", wordCount);

    free(inputStr);
    return 0;
}