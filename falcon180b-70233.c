//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to remove all whitespace characters from a string
void remove_whitespace(char *str) {
    int i = 0;
    int j = 0;
    while (str[i]) {
        if (!isspace(str[i])) {
            str[j++] = str[i];
        }
        i++;
    }
    str[j] = '\0';
}

// Function to reverse a string
void reverse_string(char *str) {
    int i = 0;
    int j = strlen(str) - 1;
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

// Function to convert a string to title case
void title_case(char *str) {
    int i = 0;
    while (str[i]) {
        if (isalpha(str[i])) {
            str[i] = toupper(str[i]);
        }
        i++;
    }
}

int main() {
    char input[1000];

    // Get user input
    printf("Enter a string: ");
    fgets(input, 1000, stdin);

    // Remove whitespace from input
    remove_whitespace(input);

    // Reverse the input
    reverse_string(input);

    // Check if the reversed input is a palindrome
    if (is_palindrome(input)) {
        printf("The input is a palindrome.\n");
    } else {
        printf("The input is not a palindrome.\n");
    }

    // Convert the input to title case
    title_case(input);

    // Print the title-cased input
    printf("The input in title case is: %s\n", input);

    return 0;
}