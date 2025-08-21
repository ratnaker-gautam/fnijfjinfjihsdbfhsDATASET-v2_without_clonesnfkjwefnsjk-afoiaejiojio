//GEMINI-pro DATASET v1.0 Category: Palindrome Checker ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_STR_LEN 1024

int is_palindrome(const char *str) {
    int i, len = strlen(str);

    for (i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0;
        }
    }

    return 1;
}

// Convert a string representation of a number to its long long integer value.
long long stoull(const char *str) {
    long long num = 0;
    int i, len = strlen(str);

    for (i = 0; i < len; i++) {
        num = num * 10 + (str[i] - '0');
    }

    return num;
}

// Check if a number is a palindrome.
int is_palindrome_number(long long num) {
    long long reversed_num = 0;

    while (num > 0) {
        reversed_num = reversed_num * 10 + num % 10;
        num /= 10;
    }

    return num == reversed_num;
}

// Find the largest palindrome that is a product of two n-digit numbers.
int main() {
    int n, i, j, max_palindrome = 0;

    printf("Enter the number of digits (n): ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid input: n must be a positive integer.\n");
        return 1;
    }

    // Find the largest n-digit number.
    long long max_num = pow(10, n) - 1;

    // Loop through all pairs of n-digit numbers.
    for (i = 1; i <= max_num; i++) {
        for (j = i; j <= max_num; j++) {
            long long product = i * j;

            // Check if the product is a palindrome.
            if (is_palindrome_number(product)) {
                max_palindrome = fmax(max_palindrome, product);
            }
        }
    }

    printf("The largest palindrome that is a product of two %d-digit numbers is: %d\n", n, max_palindrome);

    return 0;
}