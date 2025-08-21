//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define MAX_LENGTH 100

// Function to reverse a string
void reverseString(char *str, char *reversed) {
    int len = strlen(str);
    for(int i = 0; i < len; i++) {
        reversed[i] = str[len - i - 1];
    }
    reversed[len] = '\0'; // Null-terminate the reversed string
}

// Function to convert a string to uppercase
void toUpperCase(char *str, char *upperStr) {
    int len = strlen(str);
    for(int i = 0; i < len; i++) {
        upperStr[i] = toupper(str[i]);
    }
    upperStr[len] = '\0'; // Null-terminate the uppercase string
}

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
    int len = strlen(str);
    for(int i = 0; i < len / 2; i++) {
        if(str[i] != str[len - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

int main() {
    char input[MAX_LENGTH];
    char reversed[MAX_LENGTH];
    char uppercased[MAX_LENGTH];

    printf("Welcome to the String Manipulation Program!\n");
    printf("Please enter a string (max %d characters): ", MAX_LENGTH - 1);
    
    // Reading user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove trailing newline character, if any
        input[strcspn(input, "\n")] = 0; 
        
        // Reverse the string
        reverseString(input, reversed);
        printf("Reversed string: %s\n", reversed);

        // Convert to uppercase
        toUpperCase(input, uppercased);
        printf("Uppercase string: %s\n", uppercased);

        // Check for palindrome
        if(isPalindrome(input)) {
            printf("'%s' is a palindrome!\n", input);
        } else {
            printf("'%s' is not a palindrome.\n", input);
        }

        // Additional Fun: Count vowels and consonants
        int vowels = 0, consonants = 0;
        for(int i = 0; input[i] != '\0'; i++) {
            char ch = tolower(input[i]);
            if (isalpha(ch)) {
                if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
                    vowels++;
                } else {
                    consonants++;
                }
            }
        }

        printf("Vowel count: %d\n", vowels);
        printf("Consonant count: %d\n", consonants);
    } else {
        printf("Error reading input!\n");
    }

    printf("Thank you for using the String Manipulation Program! Bye!\n");
    return 0;
}