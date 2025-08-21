//Falcon-180B DATASET v1.0 Category: Text processing ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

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
        if (tolower(str[i])!= tolower(str[j])) {
            return 0;
        }
    }
    return 1;
}

int main() {
    char input[1000];
    char reversed[1000];
    int isPal;

    // Prompt user to enter a string
    printf("Enter a string: ");
    fgets(input, sizeof(input), stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Reverse the input string
    reverseString(input);

    // Check if the reversed string is a palindrome
    isPal = isPalindrome(input);

    // Print the result
    if (isPal) {
        printf("The reversed string is a palindrome.\n");
    } else {
        printf("The reversed string is not a palindrome.\n");
    }

    return 0;
}