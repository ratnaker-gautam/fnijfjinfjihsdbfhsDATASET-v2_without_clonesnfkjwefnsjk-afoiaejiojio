//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STR_LEN 256

// Function declarations
void reverseString(char str[]);
void toUpperCase(char str[]);
int isPalindrome(char str[]);
void characterFrequency(char str[]);

int main() {
    char inputStr[MAX_STR_LEN];

    printf("Enter a string (max length %d): ", MAX_STR_LEN - 1);
    fgets(inputStr, MAX_STR_LEN, stdin);

    // Remove newline character from fgets
    inputStr[strcspn(inputStr, "\n")] = '\0';

    printf("\nYou entered: %s\n", inputStr);

    // Reverse the string
    reverseString(inputStr);
    printf("Reversed String: %s\n", inputStr);

    // Convert to uppercase
    toUpperCase(inputStr);
    printf("Uppercase String: %s\n", inputStr);

    // Check for palindrome
    if (isPalindrome(inputStr)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    // Character frequency
    characterFrequency(inputStr);

    return 0;
}

// Function to reverse a string in place
void reverseString(char str[]) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        char temp = str[i];
        str[i] = str[length - 1 - i];
        str[length - 1 - i] = temp;
    }
}

// Function to convert a string to uppercase
void toUpperCase(char str[]) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

// Function to check if a string is a palindrome
int isPalindrome(char str[]) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Function to compute and print character frequency in a string
void characterFrequency(char str[]) {
    int frequency[256] = {0}; // Array to store frequency of characters

    for (int i = 0; str[i]; i++) {
        frequency[(unsigned char)str[i]]++;
    }

    printf("Character Frequency:\n");
    for (int i = 0; i < 256; i++) {
        if (frequency[i] > 0) {
            printf("'%c': %d\n", (char)i, frequency[i]);
        }
    }
}