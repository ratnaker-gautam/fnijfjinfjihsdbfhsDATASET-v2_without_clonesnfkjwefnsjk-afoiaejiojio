//Falcon-180B DATASET v1.0 Category: Text processing ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to remove all vowels from a string
void removeVowels(char* str) {
    char vowels[] = "aeiouAEIOU";
    int i, j;

    for (i = 0, j = 0; str[i]!= '\0'; i++) {
        if (strchr(vowels, str[i]) == NULL) {
            str[j++] = str[i];
        }
    }
    str[j] = '\0';
}

// Function to reverse a string
void reverseString(char* str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to check if a string is a palindrome
int isPalindrome(char* str) {
    int i, j;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if (str[i]!= str[j]) {
            return 0;
        }
    }

    return 1;
}

int main(int argc, char* argv[]) {
    char inputStr[1000];

    // Get user input
    printf("Enter a string: ");
    fgets(inputStr, sizeof(inputStr), stdin);

    // Remove all vowels from the string
    removeVowels(inputStr);

    // Reverse the string
    reverseString(inputStr);

    // Check if the string is a palindrome
    if (isPalindrome(inputStr)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}