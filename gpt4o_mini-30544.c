//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

void clearBuffer() {
    while (getchar() != '\n'); // Clear the input buffer
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void removeSpacesAndPunctuation(char *source, char *destination) {
    int j = 0;
    for (int i = 0; source[i]; i++) {
        if (isalnum(source[i])) { // Only include alphanumeric characters
            destination[j++] = source[i];
        }
    }
    destination[j] = '\0'; // Null terminate the destination string
}

int isPalindrome(char *str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // It's a palindrome
}

void printResult(int result) {
    if (result) {
        printf("\n🎉 Hooray! It's a Palindrome! 🎉\n");
    } else {
        printf("\n😢 Oh no! It's not a Palindrome. 😢\n");
    }
}

int main() {
    char input[MAX_LENGTH];
    char filtered[MAX_LENGTH];

    printf("🌟 Welcome to the C Palindrome Checker! 🌟\n");
    printf("Enter a phrase (up to %d characters): ", MAX_LENGTH - 1);
    
    // Let's get the input
    fgets(input, sizeof(input), stdin);
    clearBuffer(); // Clear any extra input just in case
    
    toLowerCase(input); // Normalize case
    removeSpacesAndPunctuation(input, filtered); // Clean up input for palindrome check
    
    printf("You entered: \"%s\"\n", input);
    printf("Filtered for checking: \"%s\"\n", filtered);
    
    // Check if the cleaned input is a palindrome
    int result = isPalindrome(filtered);
    
    // Print out the result
    printResult(result);
    
    printf("Thank you for using the C Palindrome Checker! 🎈\n");
    return 0;
}