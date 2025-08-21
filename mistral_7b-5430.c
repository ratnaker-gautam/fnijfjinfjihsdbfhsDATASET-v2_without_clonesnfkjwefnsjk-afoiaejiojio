//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

// Function to find the length of a string
int strLength(char *str) {
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

// Function to check if a string is palindrome
int isPalindrome(char *str) {
    int start = 0;
    int end = strLength(str) - 1;

    while (start < end) {
        if (str[start++] != str[end--]) {
            return 0;
        }
    }

    return 1;
}

// Function to print the acronym of a string
void printAcronym(char *str) {
    int cap = 1;
    int i;

    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            if (cap) {
                printf("%c", str[i]);
                cap = 0;
            }
        } else {
            cap = 1;
        }
    }

    printf(".\n");
}

// Function to convert a string to uppercase
void strToUpper(char *str) {
    int i;

    for (i = 0; str[i] != '\0'; i++) {
        if (isalpha(str[i])) {
            str[i] = toupper(str[i]);
        }
    }
}

// Function to convert a string to lowercase
void strToLower(char *str) {
    int i;

    for (i = 0; str[i] != '\0'; i++) {
        if (isalpha(str[i])) {
            str[i] = tolower(str[i]);
        }
    }
}

int main() {
    char str[MAX_SIZE];

    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);

    printf("Original String: %s\n", str);

    // Remove the newline character from the string
    str[strcspn(str, "\n")] = '\0';

    strToUpper(str);
    printf("String in Uppercase: %s\n", str);

    strToLower(str);
    printf("String in Lowercase: %s\n", str);

    printAcronym(str);

    if (isPalindrome(str)) {
        printf("%s is a palindrome.\n", str);
    } else {
        printf("%s is not a palindrome.\n", str);
    }

    return 0;
}