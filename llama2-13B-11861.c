//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to reverse a string
void reverse_string(char *str) {
    int i, j, temp;

    // Find the middle of the string
    i = strlen(str) / 2;
    j = strlen(str) - i;

    // Swap the first half and the second half
    for (i = 0; i < j; i++) {
        temp = str[i];
        str[i] = str[j + i];
        str[j + i] = temp;
    }
}

// Function to check if a string is a palindrome
int is_palindrome(char *str) {
    int i, j;

    // Check if the string is empty
    if (strlen(str) == 0) {
        return 1;
    }

    // Find the middle of the string
    i = strlen(str) / 2;
    j = strlen(str) - i;

    // Compare the first half and the second half
    for (i = 0; i < j; i++) {
        if (str[i] != str[j + i]) {
            return 0;
        }
    }

    return 1;
}

int main() {
    char str[100];

    // Get a string from the user
    printf("Enter a string: ");
    fgets(str, 100, stdin);

    // Reverse the string
    reverse_string(str);

    // Check if the string is a palindrome
    if (is_palindrome(str)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}