//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: portable
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 1000 // Maximum length of a word

bool isPalindrome(char* word); // Function to check if a word is a palindrome

int main() {
    char input[MAX_WORD_LENGTH];
    printf("Enter a word to check if it is a palindrome: ");
    fgets(input, MAX_WORD_LENGTH, stdin); // Read input from user

    char* word = strtok(input, "\n"); // Remove newline character from input
    if (word == NULL) {
        printf("Invalid input.\n");
        return 1;
    }

    if (isPalindrome(word)) {
        printf("%s is a palindrome.\n", word);
    } else {
        printf("%s is not a palindrome.\n", word);
    }

    return 0;
}

bool isPalindrome(char* word) {
    int length = strlen(word);
    char reversed[MAX_WORD_LENGTH];
    strcpy(reversed, word);
    reverse(reversed, length); // Reverse the word

    return strcmp(word, reversed) == 0; // Compare the original word with the reversed word
}

void reverse(char* str, int length) {
    int i = 0;
    int j = length - 1;
    while (i < j) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}