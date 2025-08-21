//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: curious
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 1000 // Maximum length of input string

int isPalindrome(char* str); // Function to check if a string is a palindrome

int main() {
    char input[MAX_LENGTH]; // Input string
    int length; // Length of input string
    
    printf("Enter a string to check if it's a palindrome: ");
    fgets(input, MAX_LENGTH, stdin); // Read input string from user
    
    length = strlen(input); // Calculate length of input string
    
    // Remove leading and trailing whitespaces from input string
    int i = 0;
    while (isspace(input[i])) {
        i++;
    }
    length -= i;
    while (length > 0 && isspace(input[length - 1])) {
        length--;
    }
    
    if (isPalindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }
    
    return 0;
}

// Function to check if a string is a palindrome
int isPalindrome(char* str) {
    int length = strlen(str);
    int i = 0;
    int j = length - 1;
    
    while (i < j) {
        if (tolower(str[i])!= tolower(str[j])) {
            return 0; // Not a palindrome
        }
        i++;
        j--;
    }
    
    return 1; // Palindrome
}