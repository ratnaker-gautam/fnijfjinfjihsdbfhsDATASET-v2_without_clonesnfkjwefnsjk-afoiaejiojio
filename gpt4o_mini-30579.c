//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: complete
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to clean the input string: remove spaces and convert to lowercase
void cleanString(const char *input, char *cleaned) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        // Ignore spaces and convert to lowercase
        if (input[i] != ' ') {
            cleaned[j++] = tolower(input[i]);
        }
    }
    cleaned[j] = '\0'; // Terminate the cleaned string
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

int main() {
    char input[MAX_LENGTH];
    char cleaned[MAX_LENGTH];

    printf("Enter a string (max %d characters): ", MAX_LENGTH - 1);
    if (fgets(input, MAX_LENGTH, stdin) == NULL) {
        printf("Error reading input.\n");
        return 1;
    }

    // Removing newline character from the input string if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Clean the input string
    cleanString(input, cleaned);

    // Check for palindrome
    if (isPalindrome(cleaned)) {
        printf("\"%s\" is a palindrome.\n", input);
    } else {
        printf("\"%s\" is not a palindrome.\n", input);
    }

    return 0;
}