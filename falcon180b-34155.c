//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: mind-bending
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

// Function to remove spaces and punctuation from a string
void cleanString(char* str) {
    int i = 0, j = 0;
    while (str[i]) {
        if (!isspace(str[i]) &&!ispunct(str[i])) {
            str[j++] = tolower(str[i]);
        }
        i++;
    }
    str[j] = '\0';
}

// Function to check if a string is a palindrome
bool isPalindrome(char* str) {
    int i = 0, j = strlen(str) - 1;
    while (i < j) {
        if (str[i]!= str[j]) {
            return false;
        }
        i++;
        j--;
    }
    return true;
}

// Function to reverse a string
void reverseString(char* str) {
    int i = 0, j = strlen(str) - 1;
    while (i < j) {
        char temp = str[i];
        str[i++] = str[j];
        str[j--] = temp;
    }
}

int main() {
    char input[1000];
    printf("Enter a string to check if it's a palindrome: ");
    fgets(input, sizeof(input), stdin);

    // Remove spaces and punctuation and convert to lowercase
    cleanString(input);

    // Check if the cleaned string is a palindrome
    if (isPalindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    // Reverse the cleaned string
    reverseString(input);

    // Output the reversed string
    printf("The reversed string is: %s\n", input);

    return 0;
}