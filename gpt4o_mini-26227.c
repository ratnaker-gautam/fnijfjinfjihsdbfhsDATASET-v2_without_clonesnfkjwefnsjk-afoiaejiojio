//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void reverseString(char *str, char *revStr, int len) {
    int j = 0;
    for (int i = len - 1; i >= 0; i--) {
        revStr[j++] = str[i];
    }
    revStr[j] = '\0'; // Null-terminate the reversed string
}

int isPalindrome(char *str) {
    int len = strlen(str);
    char revStr[len + 1]; // Array to keep reversed string

    reverseString(str, revStr, len);

    // Comparing the original string with the reversed string
    return strcmp(str, revStr) == 0;
}

void sanitizeInput(char *input, char *sanitized, int *len) {
    int j = 0;
    for(int i = 0; input[i] != '\0'; i++) {
        if (isalnum(input[i])) { // Check if the character is alphanumeric
            sanitized[j++] = tolower(input[i]); // Convert to lowercase
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string
    *len = j; // Update the length
}

int main() {
    char input[256];
    char sanitized[256];
    int length;

    printf("**WELL, WHAT DO WE HAVE HERE?!**\n");
    printf("Enter a string to check if it's a palindrome: ");
    fgets(input, sizeof(input), stdin); // Get the input

    // Removing trailing newline if present
    input[strcspn(input, "\n")] = 0;

    // SANITIZING INPUT
    sanitizeInput(input, sanitized, &length);
    
    printf("\nSanitized Input: %s\n", sanitized);
    printf("Checking if the sanitized string is a PALINDROME...\n");

    // Check if it’s a palindrome
    if (isPalindrome(sanitized)) {
        printf("**OMG! IT’S A PALINDROME!**\n");
    } else {
        printf("**OH NO! NOT A PALINDROME!**\n");
    }

    // Allowing the user to try again
    char choice;
    do {
        printf("\nWould you like to check another string? (y/n): ");
        choice = getchar();
        while (getchar() != '\n'); // Clear input buffer
        if (choice == 'y') {
            printf("Enter another string to check: ");
            fgets(input, sizeof(input), stdin);
            input[strcspn(input, "\n")] = 0; // Remove newline

            // SANITIZING INPUT
            sanitizeInput(input, sanitized, &length);
            printf("\nSanitized Input: %s\n", sanitized);
            printf("Checking if the sanitized string is a PALINDROME...\n");
            
            if (isPalindrome(sanitized)) {
                printf("**OMG! IT’S A PALINDROME!**\n");
            } else {
                printf("**OH NO! NOT A PALINDROME!**\n");
            }
        } else if (choice == 'n') {
            printf("**GOODBYE! STAY SAFE OUT THERE!**\n");
            break;
        } else {
            printf("**WHAT?! PLEASE CHOOSE 'y' OR 'n'!**\n");
        }
    } while (1);

    return 0;
}