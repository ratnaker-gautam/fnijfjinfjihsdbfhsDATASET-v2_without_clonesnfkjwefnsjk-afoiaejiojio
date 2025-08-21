//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_SIZE 1000

int is_palindrome(char* str);

int main() {
    char input[MAX_SIZE];
    printf("Enter a string to check if it is a palindrome: ");
    fgets(input, MAX_SIZE, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character

    if (is_palindrome(input)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}

int is_palindrome(char* str) {
    int i, j;
    char cleaned_str[MAX_SIZE];
    strcpy(cleaned_str, str);

    for (i = 0, j = strlen(cleaned_str) - 1; i < j; i++, j--) {
        if (!isalnum(cleaned_str[i])) {
            cleaned_str[i] = '\0';
        }

        if (!isalnum(cleaned_str[j])) {
            cleaned_str[j] = '\0';
        }
    }

    i = 0;
    j = strlen(cleaned_str) - 1;

    while (i < j) {
        if (cleaned_str[i]!= cleaned_str[j]) {
            return 0;
        }

        i++;
        j--;
    }

    return 1;
}