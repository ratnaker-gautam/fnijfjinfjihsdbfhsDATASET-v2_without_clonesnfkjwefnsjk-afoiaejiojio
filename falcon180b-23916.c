//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

// Function to reverse a string
void reverse_string(char* str) {
    int len = strlen(str);
    char temp;

    // Iterate through the string, swapping characters
    for (int i = 0; i < len / 2; i++) {
        temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to check if a string is a palindrome
int is_palindrome(char* str) {
    int len = strlen(str);

    // Reverse the string and compare it to the original
    reverse_string(str);
    if (strcmp(str, str) == 0) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char input_string[MAX_SIZE];

    // Prompt the user to enter a string
    printf("Enter a string: ");
    fgets(input_string, MAX_SIZE, stdin);

    // Remove the newline character from the input string
    input_string[strcspn(input_string, "\n")] = '\0';

    // Check if the input string is a palindrome
    if (is_palindrome(input_string)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}