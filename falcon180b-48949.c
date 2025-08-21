//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define PASSWORD_MIN_LENGTH 8
#define PASSWORD_MAX_LENGTH 64
#define PASSWORD_WEAK 0
#define PASSWORD_MEDIUM 1
#define PASSWORD_STRONG 2
#define PASSWORD_VERY_STRONG 3

int check_password_strength(char *password);

int main() {
    char password[PASSWORD_MAX_LENGTH];

    printf("Enter your password: ");
    fgets(password, PASSWORD_MAX_LENGTH, stdin);
    password[strcspn(password, "\n")] = '\0';

    int strength = check_password_strength(password);

    switch (strength) {
        case PASSWORD_WEAK:
            printf("Weak password\n");
            break;
        case PASSWORD_MEDIUM:
            printf("Medium password\n");
            break;
        case PASSWORD_STRONG:
            printf("Strong password\n");
            break;
        case PASSWORD_VERY_STRONG:
            printf("Very strong password\n");
            break;
    }

    return 0;
}

int check_password_strength(char *password) {
    int length = strlen(password);

    if (length < PASSWORD_MIN_LENGTH || length > PASSWORD_MAX_LENGTH) {
        return PASSWORD_WEAK;
    }

    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special_char = 0;

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else {
            has_special_char = 1;
        }
    }

    if (!has_uppercase ||!has_lowercase ||!has_digit ||!has_special_char) {
        return PASSWORD_WEAK;
    }

    return PASSWORD_STRONG;
}