//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to remove special characters and convert to lowercase
void process_string(char *str) {
    int i = 0, j = 0;
    while (str[i] != '\0') {
        if (isalpha(str[i])) {
            str[j] = tolower(str[i]);
            i++;
            j++;
        } else {
            i++;
        }
    }
    str[j] = '\0'; // Null terminate the string
}

// Function to check if a string is a palindrome
int is_palindrome(char *str) {
    int start = 0, end = strlen(str) - 1;
    while (start < end) {
        if (str[start] != str[end]) {
            return 0;
        }
        start++;
        end--;
    }
    return 1;
}

// Function to print the result
void print_result(char *str) {
    int is_it = is_palindrome(str);
    if (is_it) {
        printf("\"%s\" is a palindrome.\n", str);
    } else {
        printf("\"%s\" is not a palindrome.\n", str);
    }
}

int main(void) {
    char input[101];

    printf("Welcome to The Mirror of Reflections, where we ponder the enigma of palindromes!\n");
    printf("Enter a word or phrase to check if it's a palindrome: ");
    fgets(input, sizeof(input), stdin);

    // Remove special characters and convert to lowercase
    process_string(input);

    print_result(input);

    return 0;
}