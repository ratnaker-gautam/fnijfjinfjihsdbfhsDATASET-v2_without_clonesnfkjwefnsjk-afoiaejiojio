//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

void clearBuffer() {
    while (getchar() != '\n');
}

void toLowercase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void removeNonAlpha(char* str) {
    int j = 0;
    for (int i = 0; str[i]; i++) {
        if (isalpha(str[i])) {
            str[j++] = str[i];
        }
    }
    str[j] = '\0';
}

int isPalindrome(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0; // NOT a palindrome!
        }
    }
    return 1; // YES! It's a palindrome!
}

void readInput(char* str) {
    printf("Enter a string (max %d characters): ", MAX_LENGTH - 1);
    fgets(str, MAX_LENGTH, stdin);
    str[strcspn(str, "\n")] = 0; // Remove trailing newline
}

int main() {
    char input[MAX_LENGTH];
    printf("Welcome to the PALINDROME CHECKER! 🎉\n");
    
    // Enter the loop to check for palindromes
    while (1) {
        // Clear the input buffer and read input
        readInput(input);
        
        // If input is empty, terminate the program
        if (strlen(input) == 0) {
            printf("😱 Empty input detected! Exiting...\n");
            break;
        }

        // Prepare the string for palindrome checking
        toLowercase(input);
        removeNonAlpha(input);
        
        // The shocking revelation
        printf("Checking if \"%s\" is a palindrome...\n", input);
        if (isPalindrome(input)) {
            printf("✨ *SHOCKING* Yes! \"%s\" is a palindrome! ✨\n", input);
        } else {
            printf("😨 *GASP* No! \"%s\" is NOT a palindrome! 😨\n", input);
        }
        
        // Ask if user wants to check another string
        printf("Would you like to check another string? (y/n): ");
        char choice = getchar();
        clearBuffer(); // Clean buffer after reading choice
        
        if (choice != 'y' && choice != 'Y') {
            printf("👋 Thank you for using the Palindrome Checker! Exiting now... 👋\n");
            break;
        } else {
            printf("💥 Awesome! Let's check another string! 💥\n");
        }
    }

    return 0;
}