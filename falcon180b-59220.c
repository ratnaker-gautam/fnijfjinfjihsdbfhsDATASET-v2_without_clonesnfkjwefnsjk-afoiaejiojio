//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define PASSWORD_MIN_LENGTH 8
#define PASSWORD_MAX_LENGTH 64

bool is_password_strong(const char* password);

int main() {
    char password[PASSWORD_MAX_LENGTH + 1] = {0};

    printf("Enter a password to check its strength:\n");
    fgets(password, sizeof(password), stdin);

    if (is_password_strong(password)) {
        printf("Strong password!\n");
    } else {
        printf("Weak password.\n");
    }

    return 0;
}

bool is_password_strong(const char* password) {
    int length = strlen(password);

    if (length < PASSWORD_MIN_LENGTH || length > PASSWORD_MAX_LENGTH) {
        return false;
    }

    bool has_uppercase = false;
    bool has_lowercase = false;
    bool has_digit = false;
    bool has_special_character = false;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);

        if (isalpha(c)) {
            has_uppercase |= isupper(c);
            has_lowercase |= islower(c);
        } else if (isdigit(c)) {
            has_digit = true;
        } else {
            has_special_character = true;
        }
    }

    return (has_uppercase && has_lowercase && has_digit && has_special_character);
}