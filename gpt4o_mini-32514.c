//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: portable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function to convert a string to lowercase
void toLowerCase(char *string) {
    for (int i = 0; string[i]; i++) {
        string[i] = tolower(string[i]);
    }
}

// Function to remove non-alphanumeric characters from the string
void removeNonAlphanumeric(char *string, char *result) {
    int j = 0;
    for (int i = 0; string[i]; i++) {
        if (isalnum((unsigned char)string[i])) {
            result[j++] = string[i];
        }
    }
    result[j] = '\0'; // Null-terminate the resultant string
}

// Function to check if the string is a palindrome
int isPalindrome(const char *string) {
    int left = 0;
    int right = strlen(string) - 1;

    while (left < right) {
        if (string[left] != string[right]) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // Is a palindrome
}

int main() {
    char input[MAX_LENGTH];
    char cleanedInput[MAX_LENGTH];

    printf("Enter a phrase or word to check if it's a palindrome: ");
    fgets(input, sizeof(input), stdin);
    
    // To remove the newline character added by fgets
    input[strcspn(input, "\n")] = 0;

    // Convert to lowercase
    toLowerCase(input);

    // Remove non-alphanumeric characters
    removeNonAlphanumeric(input, cleanedInput);

    // Check if cleaned input is a palindrome
    if (isPalindrome(cleanedInput)) {
        printf("The input is a palindrome!\n");
    } else {
        printf("The input is not a palindrome.\n");
    }

    return 0;
}