//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: real-life
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 1000

int isPalindrome(char* str) {
    int length = strlen(str);
    int i = 0;
    int j = length - 1;

    // Remove non-alphanumeric characters and convert to lowercase
    while (i < length) {
        if (!isalnum(str[i])) {
            str[i] = '\0';
            strcat(str, &str[i+1]);
            length--;
        } else {
            str[i] = tolower(str[i]);
            i++;
        }
    }

    while (j >= 0) {
        if (!isalnum(str[j])) {
            str[j] = '\0';
            strcat(str, &str[j+1]);
            length--;
        } else {
            if (tolower(str[i])!= tolower(str[j])) {
                return 0;
            }
            i++;
            j--;
        }
    }

    return 1;
}

int main() {
    char input[MAX_LENGTH];

    printf("Enter a string to check if it's a palindrome: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove trailing newline character
    input[strcspn(input, "\n")] = '\0';

    if (isPalindrome(input)) {
        printf("The input string is a palindrome.\n");
    } else {
        printf("The input string is not a palindrome.\n");
    }

    return 0;
}