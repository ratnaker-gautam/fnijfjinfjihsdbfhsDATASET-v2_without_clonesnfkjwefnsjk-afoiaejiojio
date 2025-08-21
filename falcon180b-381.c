//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

// Function to check if a string is a palindrome
int isPalindrome(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i]!= str[len - i - 1]) {
            return 0;
        }
    }
    return 1;
}

// Function to find the longest palindrome substring
int longestPalindrome(char* str) {
    int len = strlen(str);
    int maxLen = 1;
    int start = 0;
    for (int i = 0; i < len; i++) {
        // Even length palindrome
        int j = i;
        while (j < len - 1 && str[j] == str[j + 1]) {
            j++;
        }
        int k = j - 1;
        while (k >= i && str[k] == str[j]) {
            k--;
        }
        int palLen = j - i + 1;
        if (palLen > maxLen && isPalindrome(str + i)) {
            maxLen = palLen;
            start = i;
        }
        // Odd length palindrome
        j = i + 1;
        k = i;
        while (j < len - 1 && str[j] == str[j + 1]) {
            j++;
        }
        while (k >= i && str[k] == str[j]) {
            k--;
        }
        palLen = j - i;
        if (palLen > maxLen && isPalindrome(str + i)) {
            maxLen = palLen;
            start = i;
        }
    }
    return maxLen;
}

int main() {
    char input[MAX_SIZE];
    printf("Enter a string: ");
    fgets(input, MAX_SIZE, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character
    int len = strlen(input);
    int maxLen = longestPalindrome(input);
    if (maxLen == 1) {
        printf("No palindrome found.\n");
    } else {
        printf("Longest palindrome substring: ");
        for (int i = 0; i < maxLen; i++) {
            printf("%c", input[i]);
        }
        printf("\n");
    }
    return 0;
}