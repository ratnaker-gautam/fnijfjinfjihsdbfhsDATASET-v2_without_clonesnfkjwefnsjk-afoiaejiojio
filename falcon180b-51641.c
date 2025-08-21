//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 20

int is_password_valid(char* password) {
    int length = strlen(password);

    if (length < MIN_PASSWORD_LENGTH || length > MAX_PASSWORD_LENGTH) {
        printf("Password length must be between %d and %d characters.\n", MIN_PASSWORD_LENGTH, MAX_PASSWORD_LENGTH);
        return 0;
    }

    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special_char = 0;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);

        if (isalpha(c)) {
            has_uppercase |= isupper(c);
            has_lowercase |= islower(c);
        } else if (isdigit(c)) {
            has_digit = 1;
        } else {
            has_special_char = 1;
        }
    }

    if (!has_uppercase ||!has_lowercase ||!has_digit ||!has_special_char) {
        printf("Password must contain at least one uppercase letter, one lowercase letter, one digit, and one special character.\n");
        return 0;
    }

    return 1;
}

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH + 1, stdin);

    int is_valid = is_password_valid(password);

    if (is_valid) {
        printf("Password is valid.\n");
    } else {
        printf("Password is not valid.\n");
    }

    return 0;
}