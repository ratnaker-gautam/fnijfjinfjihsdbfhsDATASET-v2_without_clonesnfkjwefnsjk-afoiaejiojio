//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: Cryptic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

void toLowercase(char* str);
int isAlphaNumeric(char ch);
void trimNonAlphaNumeric(char *src, char *dest);
int isPalindrome(const char *str);
void printResult(const char *str, int result);

int main() {
    char input[MAX_LENGTH];
    char cleaned[MAX_LENGTH];

    printf("Enter a phrase to check for palindrome: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove the newline character from the input
    input[strcspn(input, "\n")] = 0;

    // Clean the input to retain only alphanumeric characters
    trimNonAlphaNumeric(input, cleaned);

    // Check if the cleaned string is a palindrome
    int result = isPalindrome(cleaned);

    // Print the result
    printResult(cleaned, result);

    return 0;
}

void toLowercase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int isAlphaNumeric(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') 
        || (ch >= 'A' && ch <= 'Z');
}

void trimNonAlphaNumeric(char *src, char *dest) {
    int j = 0;
    for (int i = 0; src[i]; i++) {
        if (isAlphaNumeric(src[i])) {
            dest[j++] = tolower(src[i]);
        }
    }
    dest[j] = '\0'; // Null-terminate cleaned string
}

int isPalindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

void printResult(const char *str, int result) {
    if (result) {
        printf("\"%s\" -> This is a Palindrome!\n", str);
    } else {
        printf("\"%s\" -> This is Not a Palindrome!\n", str);
    }
}