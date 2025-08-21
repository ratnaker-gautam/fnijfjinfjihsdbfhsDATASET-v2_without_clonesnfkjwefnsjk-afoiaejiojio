//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to count the number of words in a string
int wordCount(char *str) {
    int count = 0;
    int inWord = 0;
    for (int i = 0; i < strlen(str); i++) {
        if (isalpha(str[i])) {
            if (!inWord) {
                count++;
                inWord = 1;
            }
        } else {
            inWord = 0;
        }
    }
    return count;
}

// Function to count the number of lines in a string
int lineCount(char *str) {
    int count = 0;
    for (int i = 0; i < strlen(str); i++) {
        if (str[i] == '\n') {
            count++;
        }
    }
    return count;
}

// Function to count the number of characters in a string
int charCount(char *str) {
    int count = 0;
    for (int i = 0; i < strlen(str); i++) {
        count++;
    }
    return count;
}

// Function to count the number of vowels in a string
int vowelCount(char *str) {
    int count = 0;
    for (int i = 0; i < strlen(str); i++) {
        char c = tolower(str[i]);
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
            count++;
        }
    }
    return count;
}

// Function to count the number of consonants in a string
int consonantCount(char *str) {
    int count = 0;
    for (int i = 0; i < strlen(str); i++) {
        char c = tolower(str[i]);
        if (isalpha(c) && c != 'a' && c != 'e' && c != 'i' && c != 'o' && c != 'u') {
            count++;
        }
    }
    return count;
}

// Function to count the number of spaces in a string
int spaceCount(char *str) {
    int count = 0;
    for (int i = 0; i < strlen(str); i++) {
        if (str[i] == ' ') {
            count++;
        }
    }
    return count;
}

// Function to count the number of punctuation marks in a string
int punctuationCount(char *str) {
    int count = 0;
    for (int i = 0; i < strlen(str); i++) {
        if (ispunct(str[i])) {
            count++;
        }
    }
    return count;
}

// Function to count the number of digits in a string
int digitCount(char *str) {
    int count = 0;
    for (int i = 0; i < strlen(str); i++) {
        if (isdigit(str[i])) {
            count++;
        }
    }
    return count;
}

// Function to count the number of uppercase letters in a string
int upperCount(char *str) {
    int count = 0;
    for (int i = 0; i < strlen(str); i++) {
        if (isupper(str[i])) {
            count++;
        }
    }
    return count;
}

// Function to count the number of lowercase letters in a string
int lowerCount(char *str) {
    int count = 0;
    for (int i = 0; i < strlen(str); i++) {
        if (islower(str[i])) {
            count++;
        }
    }
    return count;
}

int main() {
    char str[] = "This is a sample string.";

    // Print the number of words, lines, characters, vowels, consonants, spaces, punctuation marks, digits, uppercase letters, and lowercase letters in the string.
    printf("Number of words: %d\n", wordCount(str));
    printf("Number of lines: %d\n", lineCount(str));
    printf("Number of characters: %d\n", charCount(str));
    printf("Number of vowels: %d\n", vowelCount(str));
    printf("Number of consonants: %d\n", consonantCount(str));
    printf("Number of spaces: %d\n", spaceCount(str));
    printf("Number of punctuation marks: %d\n", punctuationCount(str));
    printf("Number of digits: %d\n", digitCount(str));
    printf("Number of uppercase letters: %d\n", upperCount(str));
    printf("Number of lowercase letters: %d\n", lowerCount(str));

    return 0;
}