//Falcon-180B DATASET v1.0 Category: Text processing ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// Function to check if a given string is a palindrome
int is_palindrome(char* str) {
    int i, j;
    int len = strlen(str);

    // Remove non-alphanumeric characters and convert to lowercase
    for (i = 0; i < len; i++) {
        if (!isalnum(str[i])) {
            str[i] = '\0';
        } else {
            str[i] = tolower(str[i]);
        }
    }

    // Check if the string is a palindrome
    for (i = 0, j = len - 1; i < j; i++, j--) {
        if (str[i]!= str[j]) {
            return 0;
        }
    }

    return 1;
}

int main() {
    char input_string[1000];
    char* token;
    int count = 0;

    // Prompt the user to enter a string
    printf("Enter a string: ");
    fgets(input_string, 1000, stdin);

    // Remove the newline character from the input string
    input_string[strcspn(input_string, "\n")] = '\0';

    // Count the number of words in the input string
    token = strtok(input_string, " ");
    while (token!= NULL) {
        count++;
        token = strtok(NULL, " ");
    }

    // Check if the input string is a palindrome
    if (is_palindrome(input_string)) {
        printf("The input string is a palindrome.\n");
    } else {
        printf("The input string is not a palindrome.\n");
    }

    // Print the number of words in the input string
    printf("The input string contains %d words.\n", count);

    return 0;
}