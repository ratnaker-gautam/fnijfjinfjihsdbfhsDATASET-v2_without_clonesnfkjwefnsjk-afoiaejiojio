//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: inquisitive
#include <stdio.h>
#include <string.h>

// Function to reverse a string
void reverse(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to convert a string to lowercase
void toLower(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] += 32;
        }
    }
}

// Function to count the number of occurrences of a character in a string
int countChar(char *str, char c) {
    int count = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == c) {
            count++;
        }
    }
    return count;
}

// Function to remove all occurrences of a character from a string
void removeChar(char *str, char c) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (str[i] == c) {
            for (int j = i; j < len; j++) {
                str[j] = str[j + 1];
            }
            len--;
            i--;
        }
    }
}

// Function to find the longest substring without repeating characters
int longestSubstring(char *str) {
    int len = strlen(str);
    int maxLen = 0;
    int start = 0;
    int end = 0;
    int charMap[256] = {0};
    while (end < len) {
        if (charMap[str[end]] == 0) {
            charMap[str[end]] = 1;
            maxLen = fmax(maxLen, end - start + 1);
            end++;
        } else {
            charMap[str[start]] = 0;
            start++;
        }
    }
    return maxLen;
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
    char str[] = "Hello World!";

    // Reverse the string
    reverse(str);
    printf("Reversed: %s\n", str);

    // Convert the string to lowercase
    toLower(str);
    printf("Lowercase: %s\n", str);

    // Count the number of occurrences of a character
    int count = countChar(str, 'l');
    printf("Number of occurrences of 'l': %d\n", count);

    // Remove all occurrences of a character
    removeChar(str, 'l');
    printf("Removed 'l': %s\n", str);

    // Find the longest substring without repeating characters
    int length = longestSubstring(str);
    printf("Longest substring without repeating characters: %d\n", length);

    // Check if the string is a palindrome
    int palindrome = isPalindrome(str);
    if (palindrome) {
        printf("Palindrome: Yes\n");
    } else {
        printf("Palindrome: No\n");
    }

    return 0;
}