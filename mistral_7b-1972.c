//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_PASSWORD_LENGTH 8

int is_password_strong(const char *password) {
    size_t length = strlen(password);

    int has_lower = 0;
    int has_upper = 0;
    int has_digit = 0;
    int has_special = 0;

    for (size_t i = 0; i < length; i++) {
        char c = password[i];
        if (isdigit(c)) {
            has_digit = 1;
        } else if (isalpha(c)) {
            if (islower(c)) {
                has_lower = 1;
            } else {
                has_upper = 1;
            }
        } else {
            has_special = 1;
            break;
        }
    }

    if (!length || length < MIN_PASSWORD_LENGTH) {
        return 0;
    }

    return has_lower && has_upper && has_digit && has_special;
}

int main() {
    char password[50];

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    // Remove the newline character left by fgets
    size_t length = strlen(password);
    if (length > 0 && password[length - 1] == '\n') {
        password[length - 1] = '\0';
    }

    int strength = is_password_strong(password);

    if (strength) {
        printf("Your password is strong.\n");
    } else {
        printf("Your password is not strong enough.\n");
        printf("It should have at least one lowercase letter,\n");
        printf("one uppercase letter,\n");
        printf("one digit,\n");
        printf("and one special character.\n");
    }

    return 0;
}