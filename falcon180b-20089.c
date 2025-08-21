//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: protected
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// function to reverse a string
void reverseString(char* str) {
    int length = strlen(str);
    char* reversed = (char*)malloc(length + 1); // allocate memory for reversed string plus terminating null character
    int i = 0;
    for (int j = length - 1; j >= 0; j--) {
        reversed[i] = str[j];
        i++;
    }
    reversed[i] = '\0'; // add terminating null character
    strcpy(str, reversed); // copy reversed string back to original string
    free(reversed); // free memory allocated for reversed string
}

// function to remove all vowels from a string
void removeVowels(char* str) {
    int length = strlen(str);
    char* vowels = "aeiouAEIOU";
    int i = 0;
    for (int j = 0; j < length; j++) {
        char c = str[j];
        if (strchr(vowels, c) == NULL) {
            str[i] = c;
            i++;
        }
    }
    str[i] = '\0'; // add terminating null character
}

// function to count the number of words in a string
int countWords(char* str) {
    int count = 0;
    char* word = strtok(str, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// function to capitalize the first letter of each word in a string
void capitalizeWords(char* str) {
    char* word = strtok(str, " ");
    while (word!= NULL) {
        char first = toupper(word[0]);
        strcat(str, first);
        strcat(str, word + 1);
        word = strtok(NULL, " ");
    }
}

int main() {
    char* str = "The quick brown fox jumps over the lazy dog.";
    printf("Original string: %s\n", str);
    reverseString(str);
    printf("Reversed string: %s\n", str);
    removeVowels(str);
    printf("String without vowels: %s\n", str);
    int numWords = countWords(str);
    printf("Number of words: %d\n", numWords);
    capitalizeWords(str);
    printf("Capitalized string: %s\n", str);
    return 0;
}