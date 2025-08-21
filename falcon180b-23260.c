//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: happy
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define PASSWORD_MIN_LENGTH 8
#define PASSWORD_MAX_LENGTH 64

int is_valid_password(char *password);

int main() {
    char password[PASSWORD_MAX_LENGTH + 1];

    printf("Welcome to the Happy Password Strength Checker!\n");
    printf("Please enter your password:\n");

    fgets(password, PASSWORD_MAX_LENGTH + 1, stdin);

    if (is_valid_password(password)) {
        printf("Your password is strong and secure!\n");
    } else {
        printf("Your password should be at least %d characters long and contain a mix of uppercase and lowercase letters, numbers, and special characters.\n", PASSWORD_MIN_LENGTH);
    }

    return 0;
}

int is_valid_password(char *password) {
    int length = strlen(password);

    if (length < PASSWORD_MIN_LENGTH || length > PASSWORD_MAX_LENGTH) {
        return 0;
    }

    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special_char = 0;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);

        if (c >= 'a' && c <= 'z') {
            has_lowercase = 1;
        } else if (c >= 'A' && c <= 'Z') {
            has_uppercase = 1;
        } else if (c >= '0' && c <= '9') {
            has_number = 1;
        } else if (!isalnum(c)) {
            has_special_char = 1;
        }
    }

    if (has_uppercase && has_lowercase && has_number && has_special_char) {
        return 1;
    } else {
        return 0;
    }
}