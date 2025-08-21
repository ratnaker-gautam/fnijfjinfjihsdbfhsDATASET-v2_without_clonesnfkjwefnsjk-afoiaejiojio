//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to print a string in reverse order
void reverseString(char *str) {
    int length = strlen(str);
    for (int i = length - 1; i >= 0; i--) {
        printf("%c", str[i]);
    }
    printf("\n");
}

// Function to check if a string is a palindrome
int isPalindrome(char *str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Palindrome
}

// Function to count the number of vowels in a string
int countVowels(char *str) {
    int count = 0;
    int length = strlen(str);
    for (int i = 0; i < length; i++) {
        char c = str[i];
        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
            count++;
        }
    }
    return count;
}

// Function to find the longest word in a string
char *longestWord(char *str) {
    char *longest = NULL;
    int maxLength = 0;
    char *start = str;
    while (*str != '\0') {
        if (*str == ' ') {
            int length = str - start;
            if (length > maxLength) {
                maxLength = length;
                longest = start;
            }
            start = str + 1;
        }
        str++;
    }
    int length = str - start;
    if (length > maxLength) {
        maxLength = length;
        longest = start;
    }
    return longest;
}

// Driver code
int main() {
    char str1[] = "Hello, world!";
    char str2[] = "racecar";
    char str3[] = "The quick brown fox jumps over the lazy dog.";

    printf("Original string: %s\n", str1);
    printf("Reversed string: ");
    reverseString(str1);

    if (isPalindrome(str2)) {
        printf("%s is a palindrome.\n", str2);
    } else {
        printf("%s is not a palindrome.\n", str2);
    }

    printf("Number of vowels in %s: %d\n", str3, countVowels(str3));

    char *longest = longestWord(str3);
    printf("Longest word in %s: %s\n", str3, longest);

    return 0;
}