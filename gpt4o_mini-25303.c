//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: distributed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function prototypes
void toLowerCase(char *str);
void removeNonAlphaNumeric(char *str);
char* reverseString(const char *str);
int isPalindrome(const char *originalStr);
void getInput(char *inputStr, int maxLen);
void displayResult(int result);

int main() {
    char inputStr[MAX_LENGTH];
    int result;

    // Getting user input
    getInput(inputStr, MAX_LENGTH); 

    // Checking for palindrome
    result = isPalindrome(inputStr);

    // Displaying the result
    displayResult(result);
    
    return 0;
}

/*
 * Function to take input from the user safely.
 * Uses fgets to prevent buffer overflow.
 */
void getInput(char *inputStr, int maxLen) {
    printf("Enter a string to check if it's a palindrome: ");
    if (fgets(inputStr, maxLen, stdin) != NULL) {
        // Remove new line character if it's present
        inputStr[strcspn(inputStr, "\n")] = 0;
    }
}

/*
 * Function to convert a string to lowercase.
 */
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

/*
 * Function to remove all non-alphanumeric characters from the input string.
 */
void removeNonAlphaNumeric(char *str) {
    char temp[MAX_LENGTH];
    int j = 0;
    
    for (int i = 0; str[i]; i++) {
        if (isalnum((unsigned char)str[i])) {
            temp[j++] = str[i];
        }
    }
    temp[j] = '\0';
    strcpy(str, temp);
}

/*
 * Function to reverse a string and return the new reversed string.
 * Allocates memory for the new string.
 */
char* reverseString(const char *str) {
    int len = strlen(str);
    char *revStr = (char *)malloc((len + 1) * sizeof(char)); // +1 for null terminator
    if (revStr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    
    for (int i = 0; i < len; i++) {
        revStr[i] = str[len - 1 - i];
    }
    revStr[len] = '\0';
    
    return revStr;
}

/*
 * Function to check if the original string is a palindrome.
 * Returns 1 if palindrome, 0 otherwise.
 */
int isPalindrome(const char *originalStr) {
    char processedStr[MAX_LENGTH];
    strcpy(processedStr, originalStr);
    
    // Process the string to ignore case and non-alphanumeric characters
    toLowerCase(processedStr);
    removeNonAlphaNumeric(processedStr);
    
    char *reversedStr = reverseString(processedStr);
    int isPalin = strcmp(processedStr, reversedStr) == 0;
    
    free(reversedStr); // Freeing allocated memory
    return isPalin;
}

/*
 * Function to display the result of palindrome check.
 */
void displayResult(int result) {
    if (result) {
        printf("The input string is a palindrome.\n");
    } else {
        printf("The input string is not a palindrome.\n");
    }
}