//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to reverse a string
char *reverseString(char *str) {
    int i, len;
    char *reversedString;

    len = strlen(str);
    reversedString = malloc(len + 1);

    for (i = 0; i < len; i++) {
        reversedString[i] = str[len - i - 1];
    }

    reversedString[len] = '\0';
    return reversedString;
}

// Function to check if a string is a palindrome
int isPalindrome(char *str) {
    int i, len;

    len = strlen(str);
    for (i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0;
        }
    }

    return 1;
}

// Function to find the longest substring without repeating characters
char *longestSubstringWithoutRepeatingCharacters(char *str) {
    int i, j, k, maxLen = 0, startIndex = 0, endIndex = 0;

    int *charMap = malloc(256 * sizeof(int));
    memset(charMap, -1, 256 * sizeof(int));

    for (i = 0; str[i] != '\0'; i++) {
        if (charMap[str[i]] >= 0) {
            if (charMap[str[i]] >= startIndex) {
                startIndex = charMap[str[i]] + 1;
            }
        }
        charMap[str[i]] = i;
        if (i - startIndex + 1 > maxLen) {
            maxLen = i - startIndex + 1;
            endIndex = i;
        }
    }

    char *substring = malloc(maxLen + 1);
    for (i = 0, j = startIndex; i < maxLen; i++, j++) {
        substring[i] = str[j];
    }
    substring[maxLen] = '\0';
    free(charMap);
    return substring;
}

// Function to print all permutations of a string
void printPermutations(char *str, int start, int end) {
    int i;
    if (start == end) {
        printf("%s\n", str);
        return;
    }
    for (i = start; i <= end; i++) {
        swap(&str[start], &str[i]);
        printPermutations(str, start + 1, end);
        swap(&str[start], &str[i]);
    }
}

// Function to swap two characters in a string
void swap(char *a, char *b) {
    char temp = *a;
    *a = *b;
    *b = temp;
}

int main() {
    char str[] = "Hello World";

    printf("Original string: %s\n", str);
    printf("Reversed string: %s\n", reverseString(str));

    if (isPalindrome(str)) {
        printf("%s is a palindrome.\n", str);
    } else {
        printf("%s is not a palindrome.\n", str);
    }

    char *longestSubstring = longestSubstringWithoutRepeatingCharacters(str);
    printf("Longest substring without repeating characters: %s\n", longestSubstring);
    free(longestSubstring);

    printf("Permutations of %s:\n", str);
    printPermutations(str, 0, strlen(str) - 1);

    return 0;
}