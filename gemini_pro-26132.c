//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to reverse a string
char* reverseString(char* str) {
    int len = strlen(str);
    char* rev = malloc(len + 1);
    int i, j;
    for (i = 0, j = len - 1; i < len; i++, j--) {
        rev[i] = str[j];
    }
    rev[len] = '\0';
    return rev;
}

// Function to check if a string is a palindrome
int isPalindrome(char* str) {
    int len = strlen(str);
    for (int i = 0, j = len - 1; i < len / 2; i++, j--) {
        if (str[i] != str[j]) {
            return 0;
        }
    }
    return 1;
}

// Function to find the longest palindrome in a string
char* longestPalindrome(char* str) {
    int len = strlen(str);
    char* longest = malloc(len + 1);
    int maxLen = 0;
    for (int i = 0; i < len; i++) {
        for (int j = i + 1; j <= len; j++) {
            char* sub = malloc(j - i + 1);
            strncpy(sub, str + i, j - i);
            sub[j - i] = '\0';
            if (isPalindrome(sub) && strlen(sub) > maxLen) {
                strcpy(longest, sub);
                maxLen = strlen(sub);
            }
            free(sub);
        }
    }
    return longest;
}

int main() {
    // Example string
    char* str = "racecar";

    // Reverse the string
    char* rev = reverseString(str);
    printf("Reversed string: %s\n", rev);

    // Check if the string is a palindrome
    int isPal = isPalindrome(str);
    printf("Is palindrome: %d\n", isPal);

    // Find the longest palindrome in the string
    char* longest = longestPalindrome(str);
    printf("Longest palindrome: %s\n", longest);

    // Free the allocated memory
    free(rev);
    free(longest);

    return 0;
}