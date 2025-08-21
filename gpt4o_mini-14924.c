//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to preprocess the input string
void preprocessString(const char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        // Ignore spaces and punctuations
        if (isalpha(input[i])) {
            output[j++] = tolower(input[i]); // Convert to lowercase
        }
    }
    output[j] = '\0'; // Null-terminate the cleaned string
}

// Function to check if the cleaned string is a palindrome
int isPalindrome(const char *str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Main function to run the palindrome checker
int main() {
    char input[256];         // To hold the user input
    char cleaned[256];      // To hold the cleaned version of the input

    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a string (max 255 characters): ");
    
    // Read user input
    fgets(input, sizeof(input), stdin);
    
    // Preprocess the input to remove non-alphabetic characters
    preprocessString(input, cleaned);
    
    // Check if the cleaned string is a palindrome
    if (isPalindrome(cleaned)) {
        printf("The string \"%s\" is a palindrome.\n", input);
    } else {
        printf("The string \"%s\" is not a palindrome.\n", input);
    }

    // Additional tests on known palindromes
    const char *knownPalindromes[] = {
        "A man, a plan, a canal, Panama!",
        "Madam, in Eden, I’m Adam.",
        "Was it a car or a cat I saw?",
        "No 'x' in Nixon."
    };

    printf("\nTesting known palindromes:\n");
    for (int i = 0; i < sizeof(knownPalindromes) / sizeof(knownPalindromes[0]); i++) {
        preprocessString(knownPalindromes[i], cleaned);
        printf("Testing: \"%s\" ", knownPalindromes[i]);
        if (isPalindrome(cleaned)) {
            printf("- is a palindrome.\n");
        } else {
            printf("- is not a palindrome.\n");
        }
    }

    // Test custom empty string case
    const char *emptyString = "";
    preprocessString(emptyString, cleaned);
    printf("\nTesting empty string: ");
    if (isPalindrome(cleaned)) {
        printf("The empty string is considered a palindrome.\n");
    } else {
        printf("The empty string is not considered a palindrome.\n");
    }
    
    // Test custom single character case
    const char *singleChar = "A";
    preprocessString(singleChar, cleaned);
    printf("\nTesting single character '%s': ", singleChar);
    if (isPalindrome(cleaned)) {
        printf("Single character is a palindrome.\n");
    } else {
        printf("Single character is not a palindrome.\n");
    }

    return 0;
}