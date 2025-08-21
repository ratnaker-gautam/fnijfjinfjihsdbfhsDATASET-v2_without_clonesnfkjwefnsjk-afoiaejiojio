//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define PASSWORD_LENGTH 8
#define PASSWORD_MIN_LENGTH 8
#define PASSWORD_MAX_LENGTH 16

int is_valid_password(char *password) {
    int length = strlen(password);

    if (length < PASSWORD_MIN_LENGTH || length > PASSWORD_MAX_LENGTH) {
        printf("Invalid password length. Password must be between %d and %d characters.\n", PASSWORD_MIN_LENGTH, PASSWORD_MAX_LENGTH);
        return 0;
    }

    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special_char = 0;

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isdigit(password[i])) {
            has_number = 1;
        } else if (!isalnum(password[i])) {
            has_special_char = 1;
        }
    }

    if (!has_uppercase) {
        printf("Password must contain at least one uppercase letter.\n");
        return 0;
    }

    if (!has_lowercase) {
        printf("Password must contain at least one lowercase letter.\n");
        return 0;
    }

    if (!has_number) {
        printf("Password must contain at least one number.\n");
        return 0;
    }

    if (!has_special_char) {
        printf("Password must contain at least one special character.\n");
        return 0;
    }

    printf("Password is valid.\n");
    return 1;
}

int main() {
    char password[PASSWORD_LENGTH];

    printf("Enter a password: ");
    fgets(password, PASSWORD_LENGTH, stdin);

    if (is_valid_password(password)) {
        printf("Password strength: ");
        if (strlen(password) <= 8) {
            printf("Weak\n");
        } else if (strlen(password) <= 12) {
            printf("Moderate\n");
        } else {
            printf("Strong\n");
        }
    }

    return 0;
}