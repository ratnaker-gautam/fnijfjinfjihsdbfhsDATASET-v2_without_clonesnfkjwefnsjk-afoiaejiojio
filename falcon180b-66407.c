//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define PASSWORD_MIN_LENGTH 8
#define PASSWORD_MAX_LENGTH 32

typedef struct {
    char *password;
    int length;
} Password;

bool is_password_valid(const Password *password) {
    if (password->length < PASSWORD_MIN_LENGTH || password->length > PASSWORD_MAX_LENGTH) {
        return false;
    }

    int has_uppercase = false;
    int has_lowercase = false;
    int has_digit = false;
    int has_special_char = false;

    for (int i = 0; i < password->length; ++i) {
        char c = tolower(password->password[i]);

        if (isalpha(c)) {
            has_uppercase |= isupper(c);
            has_lowercase |= islower(c);
        } else if (isdigit(c)) {
            has_digit = true;
        } else if (isalnum(c)) {
            has_special_char = true;
        }
    }

    return has_uppercase && has_lowercase && has_digit && has_special_char;
}

int main() {
    char password[PASSWORD_MAX_LENGTH + 1];
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);

    Password p = {
       .password = password,
       .length = strlen(password)
    };

    if (is_password_valid(&p)) {
        printf("Password is valid.\n");
    } else {
        printf("Password is not valid.\n");
    }

    return 0;
}