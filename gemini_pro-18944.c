//GEMINI-pro DATASET v1.0 Category: Palindrome Checker ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to check if a string is a palindrome
int isPalindrome(char* string)
{
    int length = strlen(string);
    int i, j;

    // Check if the string is empty or has only one character
    if (length == 0 || length == 1) {
        return 1;
    }

    // Start comparing characters from the beginning and end of the string
    for (i = 0, j = length - 1; i < length / 2; i++, j--) {
        if (string[i] != string[j]) {
            return 0;
        }
    }

    // If all characters match, return true
    return 1;
}

// Function to find all possible palindromic substrings in a string
char** findPalindromicSubstrings(char* string, int* count)
{
    int length = strlen(string);
    char** palindromicSubstrings = (char**)malloc(sizeof(char*) * length * length);
    int index = 0;

    // Iterate over all possible substrings
    for (int i = 0; i < length; i++) {
        for (int j = i + 1; j <= length; j++) {
            char* substring = strndup(string + i, j - i);

            // Check if the substring is a palindrome
            if (isPalindrome(substring)) {
                palindromicSubstrings[index++] = substring;
            }
        }
    }

    *count = index;
    return palindromicSubstrings;
}

// Function to print all palindromic substrings in a string
void printPalindromicSubstrings(char* string)
{
    int count = 0;
    char** palindromicSubstrings = findPalindromicSubstrings(string, &count);

    printf("Watson: I have found %d palindromic substrings in the string '%s':\n", count, string);
    for (int i = 0; i < count; i++) {
        printf("  - %s\n", palindromicSubstrings[i]);
    }
}

int main()
{
    // Define the string to be checked
    char* string = "SherlockHolmes";

    // Print the original string
    printf("Watson: The string to be checked is '%s'.\n", string);

    // Check if the string is a palindrome
    if (isPalindrome(string)) {
        printf("Watson: The string is a palindrome.\n");
    } else {
        printf("Watson: The string is not a palindrome.\n");
    }

    // Find all possible palindromic substrings in the string
    printPalindromicSubstrings(string);

    return 0;
}