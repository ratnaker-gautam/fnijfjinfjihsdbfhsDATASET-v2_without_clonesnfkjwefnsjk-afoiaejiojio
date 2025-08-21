//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function prototypes
void getInput(char str[], int maxLength);
void removeSpacesAndLowercase(char *str);
int isPalindrome(char *str);

// Main function
int main() {
    char str[MAX_LENGTH];

    // Getting user input
    getInput(str, MAX_LENGTH);

    // Display the original string
    printf("You entered: %s\n", str);

    // Normalize the string by removing spaces and converting to lowercase
    removeSpacesAndLowercase(str);

    // Check if the string is a palindrome
    if (isPalindrome(str)) {
        printf("'%s' is a palindrome!\n", str);
    } else {
        printf("'%s' is not a palindrome.\n", str);
    }

    return 0;
}

// Function to get user input
void getInput(char str[], int maxLength) {
    printf("Enter a string: ");
    fgets(str, maxLength, stdin);
    
    // Remove the newline character if present
    str[strcspn(str, "\n")] = 0;
}

// Function to remove spaces and convert to lowercase
void removeSpacesAndLowercase(char *str) {
    char temp[MAX_LENGTH];
    int j = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        // Check if the character is not a space
        if (!isspace((unsigned char)str[i])) {
            // Convert to lowercase and store in temporary string
            temp[j++] = tolower((unsigned char)str[i]);
        }
    }
    temp[j] = '\0'; // Null terminate the temporary string

    // Copy the modified string back
    strcpy(str, temp);
}

// Function to check if the string is a palindrome
int isPalindrome(char *str) {
    int start = 0;
    int end = strlen(str) - 1;

    while (start < end) {
        if (str[start] != str[end]) {
            return 0; // Not a palindrome
        }
        start++;
        end--;
    }
    return 1; // Is a palindrome
}