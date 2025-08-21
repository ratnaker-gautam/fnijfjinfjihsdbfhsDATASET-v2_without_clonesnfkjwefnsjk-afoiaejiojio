//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000 // maximum length of input string

// function to check if a character is a letter or digit
int is_alpha_numeric(char c) {
    if (isalpha(c) || isdigit(c)) {
        return 1;
    } else {
        return 0;
    }
}

// function to reverse a string
void reverse_string(char* str) {
    int i = 0;
    int j = strlen(str) - 1;
    char temp;

    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

// function to check if a string is a palindrome
int is_palindrome(char* str) {
    int i = 0;
    int j = strlen(str) - 1;
    while (i < j) {
        if (tolower(str[i])!= tolower(str[j])) {
            return 0;
        }
        i++;
        j--;
    }
    return 1;
}

int main() {
    char input_string[MAX_LENGTH];
    printf("Enter a string to check if it is a palindrome: ");
    fgets(input_string, MAX_LENGTH, stdin); // read input string from user

    // remove trailing newline character
    int len = strlen(input_string);
    if (len > 0 && input_string[len - 1] == '\n') {
        input_string[len - 1] = '\0';
        len--;
    }

    // check if input string is empty or contains only whitespace
    if (len == 0 || strspn(input_string, " \t\r\n") == len) {
        printf("Input string is empty or contains only whitespace.\n");
        return 0;
    }

    // check if input string contains only letters and digits
    int contains_invalid_char = 0;
    for (int i = 0; i < len; i++) {
        if (!is_alpha_numeric(input_string[i])) {
            contains_invalid_char = 1;
            break;
        }
    }
    if (contains_invalid_char) {
        printf("Input string contains invalid characters.\n");
        return 0;
    }

    // reverse input string and compare with original
    reverse_string(input_string);
    if (strcmp(input_string, input_string) == 0) {
        printf("Input string is a palindrome.\n");
    } else {
        printf("Input string is not a palindrome.\n");
    }

    return 0;
}