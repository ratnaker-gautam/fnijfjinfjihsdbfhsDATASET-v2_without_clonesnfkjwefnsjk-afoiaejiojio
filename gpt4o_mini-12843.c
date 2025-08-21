//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: lively
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 1000

void clearBuffer() {
    while (getchar() != '\n'); // Clear the input buffer to avoid issues.
}

void toLowercase(char str[]) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void removeNonAlphanum(char src[], char dest[]) {
    int j = 0;
    for (int i = 0; src[i]; i++) {
        if (isalnum(src[i])) {
            dest[j++] = src[i];
        }
    }
    dest[j] = '\0'; // Null-terminate the destination string.
}

int isPalindrome(char str[]) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - i - 1]) {
            return 0; // Not a palindrome.
        }
    }
    return 1; // It is a palindrome!
}

int main() {
    char originalInput[MAX_LEN];
    char processedInput[MAX_LEN];

    printf("** Welcome to the Lively Palindrome Checker! **\n");
    printf("Enter a word or phrase (max %d characters):\n", MAX_LEN - 1);
    
    fgets(originalInput, sizeof(originalInput), stdin);
    originalInput[strcspn(originalInput, "\n")] = '\0'; // Remove trailing newline.

    // Convert the original input to lowercase
    toLowercase(originalInput);

    // Remove non-alphanumeric characters
    removeNonAlphanum(originalInput, processedInput);

    // Checking for palindrome
    if (isPalindrome(processedInput)) {
        printf("🎉 Hooray! \"%s\" is a palindrome!\n", originalInput);
    } else {
        printf("😢 Oops! \"%s\" is not a palindrome.\n", originalInput);
    }

    printf("Thank you for using the Lively Palindrome Checker! 🌟\n");
    return 0;
}