//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Cyberpunk
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 32

bool is_password_strong(const char *password) {
    size_t length = strlen(password);
    if (length < MIN_PASSWORD_LENGTH || length > MAX_PASSWORD_LENGTH) {
        return false;
    }

    bool has_uppercase = false;
    bool has_lowercase = false;
    bool has_digit = false;
    bool has_special = false;

    for (size_t i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (isalpha(c)) {
            if (isupper(c)) {
                has_uppercase = true;
            } else {
                has_lowercase = true;
            }
        } else if (isdigit(c)) {
            has_digit = true;
        } else {
            has_special = true;
        }
    }

    return has_uppercase && has_lowercase && has_digit && has_special;
}

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    if (is_password_strong(password)) {
        printf("Your password is strong.\n");
    } else {
        printf("Your password is weak.\n");
    }

    return 0;
}