//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: protected
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 64

enum {
    PASSWORD_WEAK,
    PASSWORD_MEDIUM,
    PASSWORD_STRONG
};

int validate_password(const char *password)
{
    int length = strlen(password);

    if (length < MIN_PASSWORD_LENGTH || length > MAX_PASSWORD_LENGTH) {
        return PASSWORD_WEAK;
    }

    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special = 0;

    for (int i = 0; i < length; i++) {
        char c = password[i];

        if (isupper(c)) {
            has_uppercase = 1;
        } else if (islower(c)) {
            has_lowercase = 1;
        } else if (isdigit(c)) {
            has_digit = 1;
        } else if (!isalnum(c)) {
            has_special = 1;
        }
    }

    if (!has_uppercase ||!has_lowercase ||!has_digit ||!has_special) {
        return PASSWORD_WEAK;
    }

    return PASSWORD_STRONG;
}

int main()
{
    char password[MAX_PASSWORD_LENGTH + 1];

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    int strength = validate_password(password);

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
    }

    return 0;
}