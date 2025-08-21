//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to convert characters to lowercase and remove non-alphanumeric characters
void cleanInput(char *source, char *dest) {
    int j = 0;
    for (int i = 0; source[i]; i++) {
        if (isalnum(source[i])) {
            dest[j++] = tolower(source[i]);
        }
    }
    dest[j] = '\0'; // Null terminate the cleaned string
}

// Function to check if the cleaned string is a palindrome
int isPalindrome(char *str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // It's a palindrome
}

// Function to print a cheerful message
void cheerfulMessage(int result) {
    if (result) {
        printf("\n🎉 Hooray! You've found a palindrome! 🥳\n");
    } else {
        printf("\n😢 Oh no! That's not a palindrome. Keep trying! 🌟\n");
    }
}

// Main function
int main() {
    char input[MAX_LENGTH];
    char cleanedInput[MAX_LENGTH];

    printf("🌈 Welcome to the Palindrome Checker! 🌈\n");
    printf("Please enter a word or phrase: ");
    
    // Get user input and handle it with care
    fgets(input, sizeof(input), stdin);
    
    // Clean the input by filtering out unwanted characters
    cleanInput(input, cleanedInput);
    
    // Check if the cleaned string is a palindrome
    int result = isPalindrome(cleanedInput);
    
    // Display the cheerful result
    cheerfulMessage(result);
    
    printf("🌟 Thank you for using our Palindrome Checker! Have a wonderful day! 🌟\n");
    return 0;
}