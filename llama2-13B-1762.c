//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STR_LEN 1024

// Function to reverse a string
void reverse_string(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to capitalize the first letter of a string
void capitalize_first_letter(char *str) {
    if (str[0] >= 'a' && str[0] <= 'z') {
        str[0] = str[0] - 'a' + 'A';
    }
}

// Function to check if a string is a palindrome
int is_palindrome(char *str) {
    int i, j;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if (str[i] != str[j]) {
            return 0;
        }
    }

    return 1;
}

// Function to replace all occurrences of a substring in a string
void replace_substring(char *str, char *substring, char *replace) {
    int i, j;

    for (i = 0, j = 0; str[i] != '\0'; i++) {
        if (strchr(substring, str[i]) != NULL) {
            str[j] = replace[0];
            j++;
        }
        str[j] = str[i];
    }
}

int main() {
    char str[MAX_STR_LEN];
    char *p;
    int r;

    // Get a string from the user
    printf("Enter a string: ");
    fgets(str, MAX_STR_LEN, stdin);

    // Reverse the string
    reverse_string(str);

    // Capitalize the first letter of the string
    capitalize_first_letter(str);

    // Check if the string is a palindrome
    if (is_palindrome(str)) {
        printf("The string is a palindrome!\n");
    } else {
        printf("The string is not a palindrome!\n");
    }

    // Replace all occurrences of "hello" with "goodbye"
    replace_substring(str, "hello", "goodbye");

    // Print the modified string
    printf("The modified string is: %s\n", str);

    // Get a new string from the user and repeat the process
    printf("Enter another string: ");
    fgets(str, MAX_STR_LEN, stdin);

    return 0;
}