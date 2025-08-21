//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: mathematical
#include <stdio.h>
#include <string.h>

/* 
   This program checks if a given string forms a palindrome.
   A palindrome is a word, phrase, number, or other sequences of characters 
   which reads the same backward as forward. 
   Examples of palindromes include "madam", "racecar", and "12321".
*/

// Function to convert string to lowercase
void toLowerCase(char str[]) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Function to remove non-alphanumeric characters and spaces
void filterString(char input[], char output[]) {
    int j = 0;
    for (int i = 0; input[i]; i++) {
        if ((input[i] >= 'A' && input[i] <= 'Z') || 
            (input[i] >= 'a' && input[i] <= 'z') || 
            (input[i] >= '0' && input[i] <= '9')) {
            output[j++] = input[i];
        }
    }
    // Null terminate the output string
    output[j] = '\0';
}

// Function to check if a string is a palindrome
int isPalindrome(char str[]) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        if (str[left] != str[right]) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // Is a palindrome
}

// Main function to execute the palindrome checking logic
int main() {
    char input[256];
    char filtered[256];

    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a string: ");
    fgets(input, sizeof(input), stdin);

    // Remove the newline character from input
    input[strcspn(input, "\n")] = 0;

    // Convert input to lowercase
    toLowerCase(input);

    // Filter the input string to remove non-alphanumeric characters
    filterString(input, filtered);

    // Check for palindrome
    if (isPalindrome(filtered)) {
        printf("The string '%s' is a palindrome.\n", input);
    } else {
        printf("The string '%s' is not a palindrome.\n", input);
    }

    printf("Thank you for using the Palindrome Checker!\n");
    return 0;
}