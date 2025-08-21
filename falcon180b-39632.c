//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define maximum length of input string
#define MAX_LENGTH 1000

// Function to remove leading/trailing spaces from a string
void trim(char* str) {
    int i, j;

    // Remove leading spaces
    for (i = 0; i < strlen(str); i++) {
        if (!isspace(str[i])) {
            break;
        }
    }

    if (i > 0) {
        for (j = i; j < strlen(str); j++) {
            str[j-i] = str[j];
        }
        str[strlen(str)-i] = '\0';
    }

    // Remove trailing spaces
    for (i = strlen(str)-1; i >= 0; i--) {
        if (!isspace(str[i])) {
            break;
        }
    }

    if (i < strlen(str)-1) {
        str[i+1] = '\0';
    }
}

// Function to reverse a string
void reverse(char* str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str)-1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to check if a string is a palindrome
int isPalindrome(char* str) {
    int i, j;
    char temp;

    // Remove leading/trailing spaces and convert to lowercase
    trim(str);
    for (i = 0; str[i]!= '\0'; i++) {
        str[i] = tolower(str[i]);
    }

    // Reverse the string
    reverse(str);

    // Compare original and reversed strings
    for (i = 0, j = strlen(str)-1; i < j; i++, j--) {
        if (str[i]!= str[j]) {
            return 0;
        }
    }

    return 1;
}

int main() {
    char input[MAX_LENGTH];
    printf("Enter a string to check if it is a palindrome:\n");
    fgets(input, MAX_LENGTH, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    if (isPalindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}