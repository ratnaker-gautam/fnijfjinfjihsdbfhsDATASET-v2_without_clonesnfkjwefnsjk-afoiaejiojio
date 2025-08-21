//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: retro
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 1000

// Function to check if a string is a palindrome
int isPalindrome(char* str) {
    int length = strlen(str);
    int start = 0;
    int end = length - 1;

    // Remove all non-alphabetic characters and convert to lowercase
    char cleanedStr[MAX_LENGTH];
    cleanedStr[0] = '\0';
    while (start < end) {
        if (isalpha(str[start])) {
            strcat(cleanedStr, tolower(str[start]));
            start++;
        }
        if (isalpha(str[end])) {
            strcat(cleanedStr, tolower(str[end]));
            end--;
        }
    }

    // Check if cleaned string is a palindrome
    int i = 0;
    int j = strlen(cleanedStr) - 1;
    while (i < j) {
        if (cleanedStr[i]!= cleanedStr[j]) {
            return 0;
        }
        i++;
        j--;
    }

    return 1;
}

int main() {
    char inputStr[MAX_LENGTH];

    // Prompt user for input
    printf("Enter a string: ");
    fgets(inputStr, MAX_LENGTH, stdin);

    // Remove trailing newline character
    inputStr[strcspn(inputStr, "\n")] = '\0';

    // Check if input string is a palindrome
    if (isPalindrome(inputStr)) {
        printf("Palindrome found!\n");
    } else {
        printf("No palindrome found.\n");
    }

    return 0;
}

/*
Sample input/output:

Enter a string: A man, a plan, a canal: Panama
Palindrome found!

Enter a string: Hello, World!
No palindrome found.
*/