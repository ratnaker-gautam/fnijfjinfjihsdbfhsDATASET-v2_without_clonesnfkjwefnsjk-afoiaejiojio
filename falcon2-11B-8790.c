//Falcon2-11B DATASET v1.0 Category: Ebook reader ; Style: shape shifting
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to convert lowercase to uppercase
void to_upper(char *str) {
    for (int i = 0; str[i]!= '\0'; i++) {
        if (islower(str[i])) {
            str[i] = toupper(str[i]);
        }
    }
}

// Function to convert uppercase to lowercase
void to_lower(char *str) {
    for (int i = 0; str[i]!= '\0'; i++) {
        if (isupper(str[i])) {
            str[i] = tolower(str[i]);
        }
    }
}

// Function to check if a character is a vowel
int is_vowel(char c) {
    if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
        return 1;
    }
    return 0;
}

// Function to capitalize the first letter of a string
void capitalize(char *str) {
    to_upper(str);
    str[0] = toupper(str[0]);
}

// Function to uncapitalize the first letter of a string
void uncapitalize(char *str) {
    to_lower(str);
    str[0] = tolower(str[0]);
}

// Function to replace all vowels in a string with the letter 'x'
void replace_vowels(char *str) {
    for (int i = 0; str[i]!= '\0'; i++) {
        if (is_vowel(str[i])) {
            str[i] = 'x';
        }
    }
}

// Function to reverse a string
void reverse(char *str) {
    int i = 0, j = strlen(str) - 1;
    while (i < j) {
        char temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

// Function to check if a string is a palindrome
int is_palindrome(char *str) {
    int i = 0, j = strlen(str) - 1;
    while (i < j) {
        if (str[i]!= str[j]) {
            return 0;
        }
        i++;
        j--;
    }
    return 1;
}

// Main function
int main() {
    char str[100];

    // Prompt the user for input
    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);

    // Convert the first letter to uppercase
    capitalize(str);

    // Convert the first letter to lowercase
    uncapitalize(str);

    // Replace all vowels with 'x'
    replace_vowels(str);

    // Reverse the string
    reverse(str);

    // Check if the string is a palindrome
    if (is_palindrome(str)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}