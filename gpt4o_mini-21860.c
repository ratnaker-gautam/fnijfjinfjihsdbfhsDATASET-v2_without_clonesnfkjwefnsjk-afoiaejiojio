//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: brave
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

void clearInputBuffer() {
    while (getchar() != '\n');
}

void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void removeNonAlpha(char *str) {
    char temp[MAX_LENGTH];
    int j = 0;
    
    for (int i = 0; str[i]; i++) {
        if (isalpha(str[i])) {
            temp[j++] = str[i];
        }
    }
    temp[j] = '\0';
    strcpy(str, temp);
}

int isPalindrome(char *str) {
    int length = strlen(str);
    
    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // It's a palindrome
}

void checkPalindrome() {
    char input[MAX_LENGTH];
    
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
    
    // Remove trailing newline character from input
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }
    
    toLowercase(input); // Convert to lowercase
    removeNonAlpha(input); // Remove non-alphabetic characters
    
    if (isPalindrome(input)) {
        printf("The given string is a palindrome!\n");
    } else {
        printf("The given string is not a palindrome.\n");
    }
}

void displayInstructions() {
    printf("Welcome to the Palindrome Checker!\n");
    printf("You can enter any string, and the program will tell you if it is a palindrome or not.\n");
    printf("Remember, punctuation and spaces don't matter\n");
    printf("Let's begin!\n");
}

int main() {
    displayInstructions();
    
    char choice;
    do {
        checkPalindrome();
        
        printf("Do you want to check another string? (Y/N): ");
        choice = getchar();
        clearInputBuffer(); // Clear the input buffer for the next iteration
    } while (choice == 'Y' || choice == 'y');
    
    printf("Thank you for using the Palindrome Checker. Goodbye!\n");
    return 0;
}