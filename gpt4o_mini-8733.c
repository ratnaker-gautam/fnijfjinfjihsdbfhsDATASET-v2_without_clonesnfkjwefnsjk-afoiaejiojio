//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function prototypes
void reverseString(char str[]);
void toUpperCase(char str[]);
void countVowelsAndConsonants(const char str[], int *vowels, int *consonants);
int isPalindrome(const char str[]);
void clearBuffer();

int main() {
    char str[MAX_LENGTH];
    int vowels = 0, consonants = 0;

    printf("Enter a string (max length %d): ", MAX_LENGTH - 1);
    fgets(str, MAX_LENGTH, stdin);
    str[strcspn(str, "\n")] = 0; // Remove newline character from the end

    // Reverse the string
    char reversed[MAX_LENGTH];
    strcpy(reversed, str);
    reverseString(reversed);
    printf("Reversed String: %s\n", reversed);

    // Convert to uppercase
    char upperStr[MAX_LENGTH];
    strcpy(upperStr, str);
    toUpperCase(upperStr);
    printf("Uppercase String: %s\n", upperStr);

    // Count vowels and consonants
    countVowelsAndConsonants(str, &vowels, &consonants);
    printf("Vowels: %d, Consonants: %d\n", vowels, consonants);

    // Check for palindrome
    if (isPalindrome(str)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}

// Function to reverse a string
void reverseString(char str[]) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        char temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

// Function to convert string to uppercase
void toUpperCase(char str[]) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper((unsigned char) str[i]);
    }
}

// Function to count vowels and consonants in a string
void countVowelsAndConsonants(const char str[], int *vowels, int *consonants) {
    *vowels = *consonants = 0;
    for (int i = 0; str[i]; i++) {
        char ch = tolower((unsigned char) str[i]);

        if (isalpha(ch)) {
            if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u') {
                (*vowels)++;
            } else {
                (*consonants)++;
            }
        }
    }
}

// Function to check if the string is a palindrome
int isPalindrome(const char str[]) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        if (tolower((unsigned char) str[i]) != tolower((unsigned char) str[length - i - 1])) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}