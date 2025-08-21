//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Dennis Ritchie
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

// Function to remove all non-alphanumeric characters from a string
void removeNonAlphaNumeric(char *str) {
    int i = 0, j = 0;
    while (str[i]) {
        if (isalnum(str[i])) {
            str[j] = str[i];
            j++;
        }
        i++;
    }
    str[j] = '\0';
}

// Function to count the number of words in a string
int countWords(char *str) {
    int count = 0;
    char *token = strtok(str, " ");
    while (token!= NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

// Function to count the number of characters in a string
int countCharacters(char *str) {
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
    char *token = strtok(str, ".?!");
    while (token!= NULL) {
        count++;
        token = strtok(NULL, ".?!");
    }
    return count;
}

int main() {
    char input[1000];
    printf("Enter a string: ");
    fgets(input, sizeof(input), stdin);
    removeNonAlphaNumeric(input);
    int numWords = countWords(input);
    int numCharacters = countCharacters(input);
    int numSentences = countSentences(input);
    printf("Number of words: %d\n", numWords);
    printf("Number of characters: %d\n", numCharacters);
    printf("Number of sentences: %d\n", numSentences);
    return 0;
}