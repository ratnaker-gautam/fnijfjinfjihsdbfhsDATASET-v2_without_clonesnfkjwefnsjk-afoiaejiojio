//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: calm
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 1000

// Function to remove spaces and punctuation from a string
void cleanString(char* str) {
    int i = 0;
    int j = 0;

    while (str[i]) {
        if (isalnum(str[i])) {
            str[j++] = tolower(str[i]);
        }
        i++;
    }

    str[j] = '\0';
}

// Function to check if a string is a palindrome
int isPalindrome(char* str) {
    int i = 0;
    int j = strlen(str) - 1;

    while (i < j) {
        if (str[i]!= str[j]) {
            return 0;
        }
        i++;
        j--;
    }

    return 1;
}

int main() {
    char input[MAX_LENGTH];

    // Prompt user for input
    printf("Enter a string to check if it is a palindrome: ");
    fgets(input, MAX_LENGTH, stdin);

    // Clean the input string
    cleanString(input);

    // Check if the input string is a palindrome
    if (isPalindrome(input)) {
        printf("The input string is a palindrome.\n");
    } else {
        printf("The input string is not a palindrome.\n");
    }

    return 0;
}