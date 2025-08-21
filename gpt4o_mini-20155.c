//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: complex
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function prototypes
void reverseString(char *str);
int countVowels(const char *str);
int isPalindrome(const char *str);
void toUpperCase(char *str);
void toLowerCase(char *str);
void printStringStatistics(const char *str);

int main() {
    char inputString[MAX_LENGTH];

    // User input
    printf("Enter a string (max 255 characters): ");
    fgets(inputString, sizeof(inputString), stdin);
    
    // Remove newline character if present
    inputString[strcspn(inputString, "\n")] = 0;

    printf("\nOriginal string: %s\n", inputString);
    
    // String manipulations
    char reversedString[MAX_LENGTH];
    strcpy(reversedString, inputString);
    reverseString(reversedString);
    printf("Reversed string: %s\n", reversedString);
    
    // Count vowels
    int vowelCount = countVowels(inputString);
    printf("Number of vowels: %d\n", vowelCount);
    
    // Check for palindrome
    if (isPalindrome(inputString)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    // Convert string case
    char upperCaseString[MAX_LENGTH];
    strcpy(upperCaseString, inputString);
    toUpperCase(upperCaseString);
    printf("Uppercase: %s\n", upperCaseString);

    char lowerCaseString[MAX_LENGTH];
    strcpy(lowerCaseString, inputString);
    toLowerCase(lowerCaseString);
    printf("Lowercase: %s\n", lowerCaseString);
    
    // Print statistics
    printStringStatistics(inputString);

    return 0;
}

// Function to reverse a string
void reverseString(char *str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        char temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

// Function to count vowels in a string
int countVowels(const char *str) {
    int count = 0;
    while (*str) {
        if (strchr("AEIOUaeiou", *str)) {
            count++;
        }
        str++;
    }
    return count;
}

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        // Skip non-alphanumeric characters
        while (left < right && !isalnum(str[left])) left++;
        while (left < right && !isalnum(str[right])) right--;
        
        if (tolower(str[left]) != tolower(str[right])) return 0;
        left++;
        right--;
    }
    return 1;
}

// Function to convert string to uppercase
void toUpperCase(char *str) {
    while (*str) {
        *str = toupper(*str);
        str++;
    }
}

// Function to convert string to lowercase
void toLowerCase(char *str) {
    while (*str) {
        *str = tolower(*str);
        str++;
    }
}

// Function to print statistics of the string
void printStringStatistics(const char *str) {
    int length = strlen(str);
    int vowelCount = countVowels(str);
    int consonantCount = length - vowelCount;

    printf("\nString Statistics:\n");
    printf("Length: %d\n", length);
    printf("Vowel Count: %d\n", vowelCount);
    printf("Consonant Count: %d\n", consonantCount);
}