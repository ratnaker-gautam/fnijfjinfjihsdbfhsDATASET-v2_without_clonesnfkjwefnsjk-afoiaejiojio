//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STRING_LENGTH 100

// Function to remove spaces and convert string to lowercase
void process_input(char *str) {
    int i = 0;
    while (str[i] != '\0') {
        if (isspace(str[i])) {
            for (int j = i; j < strlen(str) - 1; j++) {
                str[j] = str[j + 1];
            }
            str[strlen(str) - 1] = '\0';
        } else {
            str[i] = tolower(str[i]);
            i++;
        }
    }
}

// Function to check if a given string is a palindrome
int is_palindrome(char *str) {
    int start = 0;
    int end = strlen(str) - 1;

    while (start < end) {
        if (str[start] != str[end]) {
            return 0;
        }
        start++;
        end--;
    }

    return 1;
}

int main() {
    char input[MAX_STRING_LENGTH];

    printf("Enter a string to check if it's a palindrome: ");
    fgets(input, sizeof(input), stdin);

    process_input(input); // Process input

    if (strlen(input) > MAX_STRING_LENGTH) {
        printf("Error: Input string is too long.\n");
        return 1;
    }

    if (is_palindrome(input)) {
        printf("%s is a palindrome.\n", input);
    } else {
        printf("%s is not a palindrome.\n", input);
    }

    return 0;
}