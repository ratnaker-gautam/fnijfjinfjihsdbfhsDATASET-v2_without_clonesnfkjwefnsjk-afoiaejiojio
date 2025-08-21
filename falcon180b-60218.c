//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: automated
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 32
#define MIN_PASSWORD_LENGTH 8
#define MIN_LOWER_CASE 1
#define MIN_UPPER_CASE 1
#define MIN_NUMBERS 1
#define MIN_SPECIAL_CHARS 1

int is_password_valid(char* password) {
    int length = strlen(password);
    if (length < MIN_PASSWORD_LENGTH || length > MAX_PASSWORD_LENGTH) {
        printf("Password must be between %d and %d characters long\n", MIN_PASSWORD_LENGTH, MAX_PASSWORD_LENGTH);
        return 0;
    }

    int has_lower_case = 0;
    int has_upper_case = 0;
    int has_numbers = 0;
    int has_special_chars = 0;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (isalpha(c)) {
            if (c >= 'a' && c <= 'z') {
                has_lower_case = 1;
            } else if (c >= 'A' && c <= 'Z') {
                has_upper_case = 1;
            }
        } else if (isdigit(c)) {
            has_numbers = 1;
        } else if (!isalpha(c) &&!isdigit(c)) {
            has_special_chars = 1;
        }
    }

    if (!has_lower_case) {
        printf("Password must contain at least one lowercase letter\n");
        return 0;
    }

    if (!has_upper_case) {
        printf("Password must contain at least one uppercase letter\n");
        return 0;
    }

    if (!has_numbers) {
        printf("Password must contain at least one number\n");
        return 0;
    }

    if (!has_special_chars) {
        printf("Password must contain at least one special character\n");
        return 0;
    }

    return 1;
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    if (is_password_valid(password)) {
        printf("Password is valid\n");
    } else {
        printf("Password is invalid\n");
    }

    return 0;
}