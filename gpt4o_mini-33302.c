//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to reverse a string
void reverseString(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

// Function to check if a string is a palindrome
int isPalindrome(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        if (str[i] != str[n - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Function to concatenate two strings
char* concatenateStrings(const char *str1, const char *str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    char *result = (char *)malloc(len1 + len2 + 1); // +1 for the null terminator
    if (result == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    strcpy(result, str1);
    strcat(result, str2);
    return result;
}

// Function to convert a string to uppercase
void toUpperCase(char *str) {
    for (int i = 0; str[i]; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') {
            str[i] = str[i] - ('a' - 'A');
        }
    }
}

// Function to calculate the frequency of each character in a string
void characterFrequency(char *str) {
    int freq[256] = {0}; // Assuming ASCII
    for (int i = 0; str[i]; i++) {
        freq[(unsigned char)str[i]]++;
    }

    printf("Character Frequencies:\n");
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            printf("'%c': %d\n", i, freq[i]);
        }
    }
}

int main() {
    char str1[100], str2[100];

    printf("Enter first string: ");
    fgets(str1, sizeof(str1), stdin);
    str1[strcspn(str1, "\n")] = 0; // Remove trailing newline

    printf("Enter second string: ");
    fgets(str2, sizeof(str2), stdin);
    str2[strcspn(str2, "\n")] = 0; // Remove trailing newline

    // Reversing the first string
    char str1Reverse[100];
    strcpy(str1Reverse, str1);
    reverseString(str1Reverse);
    printf("Reversed first string: %s\n", str1Reverse);

    // Checking if the first string is a palindrome
    if (isPalindrome(str1)) {
        printf("The first string is a palindrome.\n");
    } else {
        printf("The first string is not a palindrome.\n");
    }

    // Concatenating strings
    char *concatenated = concatenateStrings(str1, str2);
    printf("Concatenated string: %s\n", concatenated);
    free(concatenated);

    // Converting first string to upper case
    char str1Upper[100];
    strcpy(str1Upper, str1);
    toUpperCase(str1Upper);
    printf("Uppercase first string: %s\n", str1Upper);

    // Calculating character frequencies
    characterFrequency(str1);

    return 0;
}