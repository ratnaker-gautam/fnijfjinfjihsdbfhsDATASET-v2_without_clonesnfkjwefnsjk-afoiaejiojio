//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to print a string in reverse order
void reverseString(char *str) {
    int len = strlen(str);
    for (int i = len - 1; i >= 0; i--) {
        printf("%c", str[i]);
    }
    printf("\n");
}

// Function to count the number of words in a string
int countWords(char *str) {
    int count = 0;
    int inWord = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == ' ' || str[i] == '\t' || str[i] == '\n') {
            inWord = 0;
        } else if (!inWord) {
            count++;
            inWord = 1;
        }
    }
    return count;
}

// Function to find the longest word in a string
char *getLongestWord(char *str) {
    int maxLen = 0;
    char *longestWord = NULL;
    char *start = str;
    while (*str != '\0') {
        if (*str == ' ' || *str == '\t' || *str == '\n') {
            if (str - start > maxLen) {
                maxLen = str - start;
                longestWord = start;
            }
            start = str + 1;
        }
        str++;
    }
    if (str - start > maxLen) {
        maxLen = str - start;
        longestWord = start;
    }
    return longestWord;
}

// Function to replace all occurrences of a character in a string
void replaceCharacter(char *str, char oldChar, char newChar) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == oldChar) {
            str[i] = newChar;
        }
    }
}

// Function to check if a string is a palindrome
int isPalindrome(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0;
        }
    }
    return 1;
}

int main() {
    char str[] = "Hello, world!";

    printf("The original string is: %s\n", str);

    printf("The reversed string is: ");
    reverseString(str);

    printf("The number of words in the string is: %d\n", countWords(str));

    char *longestWord = getLongestWord(str);
    printf("The longest word in the string is: %s\n", longestWord);

    replaceCharacter(str, 'l', 'x');
    printf("The string after replacing all occurrences of 'l' with 'x': %s\n", str);

    int isPalindromeResult = isPalindrome(str);
    if (isPalindromeResult) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}