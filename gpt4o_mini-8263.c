//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function declarations
void removeWhitespaceAndPunct(char *input, char *output);
int isPalindrome(const char *str);

int main() {
    char input[MAX_LENGTH];
    char cleanedInput[MAX_LENGTH];

    // Prompt user for input
    printf("Enter a string to check if it's a palindrome: ");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove trailing newline character
        input[strcspn(input, "\n")] = '\0'; 

        // Clean the input string by removing punctuation and spaces
        removeWhitespaceAndPunct(input, cleanedInput);

        // Check if the cleaned input is a palindrome
        if (isPalindrome(cleanedInput)) {
            printf("\"%s\" is a palindrome.\n", input);
        } else {
            printf("\"%s\" is not a palindrome.\n", input);
        }
    } else {
        fprintf(stderr, "Error reading input.\n");
        return 1;
    }

    return 0;
}

// Function to remove whitespace and punctuation from the input string
void removeWhitespaceAndPunct(char *input, char *output) {
    int j = 0;  // index for cleaned output

    for (int i = 0; input[i]; i++) {
        // Check if the character is alphanumeric
        if (isalnum((unsigned char)input[i])) {
            // Convert to lowercase and store in output
            output[j++] = tolower((unsigned char)input[i]);
        }
    }
    output[j] = '\0';  // Null terminate the string
}

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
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