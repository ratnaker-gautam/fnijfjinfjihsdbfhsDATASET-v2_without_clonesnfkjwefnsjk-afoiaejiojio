//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: Cyberpunk
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

int isPalindrome(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (tolower(str[i])!= tolower(str[len - 1 - i])) {
            return 0;
        }
    }
    return 1;
}

int isPalindromeIgnoreSpaces(char* str) {
    int len = strlen(str);
    char* cleanedStr = (char*) malloc(len + 1);
    int cleanedLen = 0;
    for (int i = 0; i < len; i++) {
        if (!isspace(str[i])) {
            cleanedStr[cleanedLen++] = tolower(str[i]);
        }
    }
    cleanedStr[cleanedLen] = '\0';
    int isPal = isPalindrome(cleanedStr);
    free(cleanedStr);
    return isPal;
}

void printPalindromes(char** words, int count) {
    printf("Palindromes found:\n");
    for (int i = 0; i < count; i++) {
        printf("%s\n", words[i]);
    }
}

int main() {
    char input[MAX_LENGTH];
    printf("Enter some text to check for palindromes:\n");
    fgets(input, MAX_LENGTH, stdin);
    char* token = strtok(input, " \n\t.,?!;:\"'");
    char** words = (char**) malloc(sizeof(char*) * 1000); // Arbitrary limit
    int wordCount = 0;
    while (token!= NULL) {
        words[wordCount++] = token;
        token = strtok(NULL, " \n\t.,?!;:\"'");
        if (wordCount >= 1000) {
            printf("Reached maximum number of words.\n");
            break;
        }
    }
    int palindromeCount = 0;
    for (int i = 0; i < wordCount; i++) {
        if (isPalindromeIgnoreSpaces(words[i])) {
            palindromeCount++;
        }
    }
    if (palindromeCount > 0) {
        printPalindromes(words, palindromeCount);
    } else {
        printf("No palindromes found.\n");
    }
    for (int i = 0; i < wordCount; i++) {
        free(words[i]);
    }
    free(words);
    return 0;
}