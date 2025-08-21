//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000
#define TRUE 1
#define FALSE 0

int is_palindrome(char* str, int length);

int main() {
    char input[MAX_LENGTH];
    int length;

    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    length = strlen(input);
    if (length > MAX_LENGTH) {
        printf("Error: string is too long\n");
        return 1;
    }

    if (is_palindrome(input, length)) {
        printf("The string is a palindrome\n");
    } else {
        printf("The string is not a palindrome\n");
    }

    return 0;
}

int is_palindrome(char* str, int length) {
    int i, j;
    char lower_str[MAX_LENGTH];

    for (i = 0, j = length - 1; i < j; i++, j--) {
        if (!isalpha(str[i])) {
            i++;
        }
        if (!isalpha(str[j])) {
            j--;
        }
        lower_str[i] = tolower(str[i]);
        lower_str[j] = tolower(str[j]);
    }
    lower_str[i] = '\0';

    for (i = 0; i < length / 2; i++) {
        if (lower_str[i]!= lower_str[length - 1 - i]) {
            return FALSE;
        }
    }

    return TRUE;
}