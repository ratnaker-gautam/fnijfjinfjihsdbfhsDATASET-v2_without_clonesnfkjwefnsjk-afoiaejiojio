//Falcon-180B DATASET v1.0 Category: Error handling ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Function to reverse a string
void reverse_string(char* str) {
    int i = 0, j = strlen(str) - 1;
    char temp;

    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

// Function to check if a string is a palindrome
int is_palindrome(char* str) {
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

int main() {
    char input_string[MAX_SIZE];
    printf("Enter a string: ");
    fgets(input_string, MAX_SIZE, stdin);

    // Remove newline character from input string
    input_string[strcspn(input_string, "\n")] = '\0';

    // Reverse the input string
    reverse_string(input_string);

    // Check if the reversed string is a palindrome
    if (is_palindrome(input_string)) {
        printf("The input string is a palindrome.\n");
    } else {
        printf("The input string is not a palindrome.\n");
    }

    return 0;
}