//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define PASSWORD_SIZE 100

void check_password_strength(char *password) {
    int length = strlen(password);
    int has_digit = 0;
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_special_char = 0;

    for (int i = 0; password[i] != '\0'; i++) {
        if (isdigit(password[i])) {
            has_digit = 1;
        }
        if (isupper(password[i])) {
            has_uppercase = 1;
        }
        if (islower(password[i])) {
            has_lowercase = 1;
        }
        if (!isalnum(password[i])) {
            has_special_char = 1;
        }
    }

    printf("Password Length: %d\n", length);
    printf("Has Digit: %d\n", has_digit);
    printf("Has Uppercase: %d\n", has_uppercase);
    printf("Has Lowercase: %d\n", has_lowercase);
    printf("Has Special Character: %d\n", has_special_char);

    int strength;
    if (length < MIN_LENGTH) {
        strength = 0;
    } else if (has_digit && has_uppercase && has_lowercase && has_special_char) {
        strength = 4;
    } else if (has_digit && (has_uppercase || has_lowercase)) {
        strength = 3;
    } else if (length >= MIN_LENGTH && (has_digit || has_uppercase || has_lowercase)) {
        strength = 2;
    } else {
        strength = 1;
    }

    printf("Password Strength: %d\n", strength);
}

int main() {
    char password[PASSWORD_SIZE];
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);

    check_password_strength(password);

    return 0;
}