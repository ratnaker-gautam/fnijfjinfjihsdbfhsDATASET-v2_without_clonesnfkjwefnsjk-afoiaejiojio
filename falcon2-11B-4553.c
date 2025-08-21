//Falcon2-11B DATASET v1.0 Category: Palindrome Checker ; Style: Ada Lovelace
#include <stdio.h>

// Function to check if a given string is a palindrome
int isPalindrome(char str[]) {
    // Base case: if string is empty, it is a palindrome
    if (str[0] == '\0') {
        return 1;
    }

    // Recursive case: check if the first and last characters are equal
    // and if the substrings are palindromes
    if (str[0] == str[strlen(str)-1]) {
        return isPalindrome(str + 1) || isPalindrome(str + strlen(str) - 2);
    }

    return 0;
}

// Function to check if a string is a palindrome
int isPalindromeString(char str[]) {
    int len = strlen(str);
    for (int i = 0; i < len/2; i++) {
        if (str[i]!= str[len-i-1]) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a string is a palindrome using recursion
int isPalindromeRecursive(char str[]) {
    if (str[0] == '\0') {
        return 1;
    }

    if (str[0] == str[strlen(str)-1]) {
        return isPalindromeRecursive(str+1) || isPalindromeRecursive(str+strlen(str)-2);
    }

    return 0;
}

// Function to check if a string is a palindrome using iteration
int isPalindromeIterative(char str[]) {
    int len = strlen(str);
    for (int i = 0; i < len/2; i++) {
        if (str[i]!= str[len-i-1]) {
            return 0;
        }
    }
    return 1;
}

int main() {
    char str[100];
    printf("Enter a string to check if it is a palindrome: ");
    fgets(str, 100, stdin);

    if (isPalindrome(str)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}