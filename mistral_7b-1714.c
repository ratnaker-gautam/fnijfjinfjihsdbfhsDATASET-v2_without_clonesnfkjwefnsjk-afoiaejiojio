//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: complete
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to remove spaces and convert string to lowercase
void prepare_string(char *str) {
    int i = 0, j = 0;

    while (str[i] != '\0') {
        if (isalpha(str[i])) {
            str[j++] = tolower(str[i]);
        }
        i++;
    }

    str[j] = '\0';
}

// Function to check if a given string is a palindrome or not
int check_palindrome(char *str) {
    int start = 0, end = strlen(str) - 1;

    // Check all character pairs in the string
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
    char str[100];

    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);

    // Remove spaces and convert string to lowercase
    prepare_string(str);

    if (check_palindrome(str)) {
        printf("The given string is a palindrome.\n");
    } else {
        printf("The given string is not a palindrome.\n");
    }

    return 0;
}