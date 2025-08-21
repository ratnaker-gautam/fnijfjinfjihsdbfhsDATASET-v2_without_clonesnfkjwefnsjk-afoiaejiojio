//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void reverseString(char *str);
int isPalindrome(const char *str);
int countVowels(const char *str);
char* concatStrings(const char *str1, const char *str2);

int main() {
    char str1[100], str2[100];
    
    // Input string 1
    printf("Enter the first string: ");
    fgets(str1, sizeof(str1), stdin);
    str1[strcspn(str1, "\n")] = 0; // Remove the newline character

    // Input string 2
    printf("Enter the second string: ");
    fgets(str2, sizeof(str2), stdin);
    str2[strcspn(str2, "\n")] = 0; // Remove the newline character

    // Reverse the first string
    reverseString(str1);
    printf("Reversed first string: %s\n", str1);

    // Check if the first string is a palindrome
    if (isPalindrome(str1)) {
        printf("The first string is a palindrome.\n");
    } else {
        printf("The first string is not a palindrome.\n");
    }

    // Count vowels in the first string
    int vowelCount = countVowels(str1);
    printf("Number of vowels in the first string: %d\n", vowelCount);

    // Concatenate strings
    char *concatenatedStr = concatStrings(str1, str2);
    printf("Concatenated string: %s\n", concatenatedStr);
    
    // Free the allocated memory
    free(concatenatedStr);
    
    return 0;
}

// Function to reverse a string in place
void reverseString(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        if (str[i] != str[n - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Function to count vowels in a string
int countVowels(const char *str) {
    int count = 0;
    while (*str) {
        char ch = tolower(*str);
        if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
            count++;
        }
        str++;
    }
    return count;
}

// Function to concatenate two strings
char* concatStrings(const char *str1, const char *str2) {
    size_t len1 = strlen(str1);
    size_t len2 = strlen(str2);
    char *result = malloc(len1 + len2 + 1); // +1 for null terminator

    if (result == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    strcpy(result, str1);
    strcat(result, str2);
    
    return result;
}