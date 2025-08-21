//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to reverse a string
void reverseString(char *str) {
    int n = strlen(str);
    for(int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

// Function to count vowels in a string
int countVowels(const char *str) {
    int count = 0;
    while(*str) {
        char c = tolower(*str++);
        if(c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
            count++;
        }
    }
    return count;
}

// Function to concatenate two strings
char* concatenateStrings(const char *str1, const char *str2) {
    size_t len1 = strlen(str1);
    size_t len2 = strlen(str2);
    char *result = (char *)malloc(len1 + len2 + 1);
    if (result) {
        strcpy(result, str1);
        strcat(result, str2);
    }
    return result;
}

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
    int start = 0;
    int end = strlen(str) - 1;
    while(start < end) {
        if(tolower(str[start]) != tolower(str[end])) {
            return 0;
        }
        start++;
        end--;
    }
    return 1;
}

int main() {
    char input1[100], input2[100];

    printf("Enter the first string: ");
    fgets(input1, sizeof(input1), stdin);
    input1[strcspn(input1, "\n")] = 0; // Remove the newline character

    printf("Enter the second string: ");
    fgets(input2, sizeof(input2), stdin);
    input2[strcspn(input2, "\n")] = 0; // Remove the newline character

    // Reverse the first string
    reverseString(input1);
    printf("Reversed string 1: %s\n", input1);

    // Count vowels in the first string
    int vowelsCount = countVowels(input1);
    printf("Number of vowels in string 1: %d\n", vowelsCount);

    // Concatenate the two strings
    char *concatenated = concatenateStrings(input1, input2);
    if (concatenated) {
        printf("Concatenated string: %s\n", concatenated);
        free(concatenated);
    } else {
        printf("Memory allocation failed during concatenation.\n");
    }

    // Check if the first string is a palindrome
    if (isPalindrome(input1)) {
        printf("String 1 is a palindrome.\n");
    } else {
        printf("String 1 is not a palindrome.\n");
    }

    // Clean up and exit
    return 0;
}