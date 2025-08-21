//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_LENGTH 1000

int is_palindrome(char *str);
int is_prime(int num);

int main() {
    char input[MAX_LENGTH];
    int i, j;

    // Prompt user for input
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Check if input is a palindrome
    if (is_palindrome(input)) {
        printf("The input string is a palindrome.\n");
    } else {
        printf("The input string is not a palindrome.\n");
    }

    return 0;
}

int is_palindrome(char *str) {
    int i, j;
    int len = strlen(str);

    // Ignore non-alphanumeric characters
    for (i = 0, j = 0; i < len; i++) {
        if (isalnum(str[i])) {
            str[j++] = tolower(str[i]);
        }
    }

    str[j] = '\0';

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if (str[i]!= str[j]) {
            return 0;
        }
    }

    return 1;
}

int is_prime(int num) {
    int i;

    if (num <= 1) {
        return 0;
    }

    for (i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) {
            return 0;
        }
    }

    return 1;
}