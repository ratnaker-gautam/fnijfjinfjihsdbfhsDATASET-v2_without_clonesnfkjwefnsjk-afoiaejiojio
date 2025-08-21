//Falcon-180B DATASET v1.0 Category: Recursive ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_LENGTH 1000

// Function to reverse a string
void reverse(char* s) {
    int i = 0, j = strlen(s) - 1;
    char temp;
    while (i < j) {
        temp = s[i];
        s[i] = s[j];
        s[j] = temp;
        i++;
        j--;
    }
}

// Function to check if a string is a palindrome
int isPalindrome(char* s) {
    int i = 0, j = strlen(s) - 1;
    while (i < j) {
        if (tolower(s[i])!= tolower(s[j])) {
            return 0;
        }
        i++;
        j--;
    }
    return 1;
}

// Function to check if a string is a palindrome using recursion
int isPalindromeRecursive(char* s) {
    int i = 0, j = strlen(s) - 1;
    if (i >= j) {
        return 1;
    }
    if (tolower(s[i])!= tolower(s[j])) {
        return 0;
    }
    return isPalindromeRecursive(s + i + 1) && isPalindromeRecursive(s + j - 1);
}

// Function to check if a string is a palindrome using recursion with memoization
int isPalindromeMemo(char* s, int memo[MAX_LENGTH][MAX_LENGTH], int i, int j) {
    if (i >= j) {
        memo[i][j] = 1;
        return 1;
    }
    if (tolower(s[i])!= tolower(s[j])) {
        memo[i][j] = 0;
        return 0;
    }
    if (memo[i][j]!= -1) {
        return memo[i][j];
    }
    memo[i][j] = isPalindromeMemo(s, memo, i + 1, j - 1) && isPalindromeMemo(s, memo, i, j - 1);
    return memo[i][j];
}

int main() {
    char input[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character
    reverse(input);
    if (isPalindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }
    return 0;
}