//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: intelligent
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

/* Function to remove non-alphanumeric characters and convert to lowercase */
void cleanString(char* str) {
    int i, j;
    for (i = 0, j = 0; str[i]!= '\0'; i++) {
        if (isalnum(str[i])) {
            str[j++] = tolower(str[i]);
        }
    }
    str[j] = '\0';
}

/* Function to check if a string is a palindrome */
int isPalindrome(char* str) {
    int i, j;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if (str[i]!= str[j]) {
            return 0;
        }
    }
    return 1;
}

/* Function to reverse a string */
void reverseString(char* str) {
    int i, j;
    char temp;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

int main() {
    char input[MAX_LENGTH];

    /* Prompt user to enter a string */
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    /* Clean the string by removing non-alphanumeric characters and converting to lowercase */
    cleanString(input);

    /* Check if the string is a palindrome */
    if (isPalindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    /* Reverse the string */
    reverseString(input);

    /* Print the reversed string */
    printf("The reversed string is: %s\n", input);

    return 0;
}