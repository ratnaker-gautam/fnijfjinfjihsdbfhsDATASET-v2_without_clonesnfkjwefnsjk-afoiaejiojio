//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

void reverseString(char *str, int length) {
    for (int i = 0; i < length / 2; i++) {
        char temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
    }
}

int isPalindrome(char *str, int length) {
    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - i - 1]) {
            return 0;
        }
    }
    return 1;
}

void convertToUpper(char *str, int length) {
    for (int i = 0; i < length; i++) {
        if (isalpha(str[i])) {
            str[i] = toupper(str[i]);
        }
    }
}

void convertToLower(char *str, int length) {
    for (int i = 0; i < length; i++) {
        if (isalpha(str[i])) {
            str[i] = tolower(str[i]);
        }
    }
}

void removeSpacesAndSpecialChars(char *str, int *length) {
    int i = 0, j = 0;
    while (str[i] != '\0') {
        if (isalnum(str[i])) {
            str[j++] = str[i];
        }
        i++;
    }
    *length = j;
    str[*length] = '\0';
}

int main() {
    char userInput[MAX_LENGTH];
    int length;

    printf("Enter a string: ");
    fgets(userInput, sizeof(userInput), stdin);

    length = strlen(userInput);
    printf("\nOriginal String: %s\n", userInput);

    // Reverse the string
    printf("Reversed String: ");
    reverseString(userInput, length);
    printf("%s\n", userInput);

    // Check if the string is a palindrome
    if (isPalindrome(userInput, length)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    // Convert the string to uppercase
    printf("Uppercase String: ");
    convertToUpper(userInput, length);
    printf("%s\n", userInput);

    // Convert the string to lowercase
    printf("Lowercase String: ");
    convertToLower(userInput, length);
    printf("%s\n", userInput);

    // Remove spaces and special characters
    printf("String without spaces and special characters: ");
    removeSpacesAndSpecialChars(userInput, &length);
    printf("%s\n", userInput);

    return 0;
}