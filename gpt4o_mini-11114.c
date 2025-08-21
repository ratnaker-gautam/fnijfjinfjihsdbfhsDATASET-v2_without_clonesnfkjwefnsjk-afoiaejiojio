//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Function to clean and prepare the string for palindrome checking.
char* clean_string(const char* str) {
    int len = strlen(str);
    char* cleaned = (char*)malloc(len + 1);
    if (cleaned == NULL) {
        printf("Memory allocation failed! Please try again later.\n");
        exit(1);
    }
    
    int j = 0;
    for (int i = 0; i < len; i++) {
        if (isalnum(str[i])) {
            cleaned[j++] = tolower(str[i]);
        }
    }
    cleaned[j] = '\0';
    return cleaned;
}

// Function that checks if a string is a palindrome.
int is_palindrome(const char* str) {
    int len = strlen(str);
    int left = 0;
    int right = len - 1;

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
    printf("Welcome to the Gratitude Palindrome Checker!\n");
    printf("Thank you for taking the time to use this program. It really means a lot!\n");

    char input[256];
    printf("Please enter a string to check if it is a palindrome: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove trailing newline character from fgets
    input[strcspn(input, "\n")] = 0;

    printf("You've entered: \"%s\"\n", input);

    char* cleaned_input = clean_string(input);
    printf("After cleaning, we have: \"%s\"\n", cleaned_input);

    if (is_palindrome(cleaned_input)) {
        printf("Thank you for sharing! 🎉 The string is a palindrome!\n");
    } else {
        printf("Thanks for your input! 😊 Unfortunately, the string is not a palindrome.\n");
    }

    free(cleaned_input); // Remember to free the allocated memory
    printf("Thank you for using the Gratitude Palindrome Checker! Have a wonderful day! 🌟\n");

    return 0;
}