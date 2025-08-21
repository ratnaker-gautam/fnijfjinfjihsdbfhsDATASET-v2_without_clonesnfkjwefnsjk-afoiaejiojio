//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: scientific
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void convertToLower(char* str);
void removeNonAlphanum(char* source, char* destination);
int isPalindrome(const char* str);
void printResult(const char* str, int result);

int main() {
    char inputString[256];
    char cleanedString[256];

    printf("Welcome to the Palindrome Checker Program!\n");
    printf("Please enter a string to check if it is a palindrome: ");
    
    // Read the input string
    fgets(inputString, sizeof(inputString), stdin);
    
    // Convert to lowercase and remove non-alphanumeric characters
    convertToLower(inputString);
    removeNonAlphanum(inputString, cleanedString);

    // Check if the cleaned string is a palindrome
    int result = isPalindrome(cleanedString);
    
    // Print the result
    printResult(inputString, result);

    return 0;
}

// Function to convert all characters in the string to lowercase
void convertToLower(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to remove all non-alphanumeric characters from the input string
void removeNonAlphanum(char* source, char* destination) {
    int j = 0;
    for (int i = 0; source[i]; i++) {
        if (isalnum(source[i])) {
            destination[j++] = source[i];
        }
    }
    destination[j] = '\0'; // Null-terminate the cleaned string
}

// Function to check if a string is a palindrome
int isPalindrome(const char* str) {
    int len = strlen(str);
    int left = 0;
    int right = len - 1;

    while (left < right) {
        if (str[left] != str[right]) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // Is a palindrome
}

// Function to print the result of the palindrome check
void printResult(const char* str, int result) {
    if (result) {
        printf("The original string: \"%s\" is a palindrome!\n", str);
    } else {
        printf("The original string: \"%s\" is not a palindrome.\n", str);
    }
}