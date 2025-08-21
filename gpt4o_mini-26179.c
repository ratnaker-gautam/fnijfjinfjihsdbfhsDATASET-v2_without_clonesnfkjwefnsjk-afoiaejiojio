//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to count characters
void countCharacters(const char *str, int *frequency) {
    while (*str) {
        if (isalpha(*str)) { // Consider only alphabetic characters
            frequency[tolower(*str) - 'a']++;
        }
        str++;
    }
}

// Function to check if the input string is a palindrome
int isPalindrome(const char *str) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        while (left < right && !isalpha(str[left])) left++;
        while (left < right && !isalpha(str[right])) right--;

        if (tolower(str[left]) != tolower(str[right])) {
            return 0; // Not a palindrome
        }

        left++;
        right--;
    }
    return 1; // Is a palindrome
}

// Function to display character frequencies
void displayFrequencies(int *frequency) {
    printf("Character Frequency:\n");
    for (int i = 0; i < 26; i++) {
        if (frequency[i] > 0) {
            printf("%c: %d\n", 'a' + i, frequency[i]);
        }
    }
}

int main() {
    char str[256];
    int frequency[26] = {0}; // Frequency array for 'a' to 'z'

    printf("Enter a word or phrase: ");
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = 0; // Remove the newline character

    // Count characters in the input
    countCharacters(str, frequency);
    
    // Check if the input is a palindrome
    int palindrome = isPalindrome(str);
    
    // Output the results
    if (palindrome) {
        printf("The string \"%s\" is a palindrome.\n", str);
    } else {
        printf("The string \"%s\" is NOT a palindrome.\n", str);
    }

    // Display frequencies
    displayFrequencies(frequency);

    return 0;
}