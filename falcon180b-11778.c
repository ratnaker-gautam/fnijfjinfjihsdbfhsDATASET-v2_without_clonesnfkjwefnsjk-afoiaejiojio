//Falcon-180B DATASET v1.0 Category: Error handling ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

// Function to reverse a string
void reverse_string(char* str, int size) {
    int i = 0;
    int j = size - 1;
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
int is_palindrome(char* str, int size) {
    int i = 0;
    int j = size - 1;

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
    char input[MAX_SIZE];
    int size;

    // Get input from user
    printf("Enter a string: ");
    fgets(input, MAX_SIZE, stdin);
    size = strlen(input) - 1;

    // Reverse the string
    reverse_string(input, size);

    // Check if the string is a palindrome
    if (is_palindrome(input, size)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}