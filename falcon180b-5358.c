//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: careful
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_PASSWORD_LENGTH 20

bool is_password_strong(char *password) {
    int length = strlen(password);
    if (length < 8) {
        printf("Password must be at least 8 characters long.\n");
        return false;
    }

    int num_uppercase = 0;
    int num_lowercase = 0;
    int num_digits = 0;
    int num_special_chars = 0;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (isalpha(c)) {
            if (isupper(c)) {
                num_uppercase++;
            } else {
                num_lowercase++;
            }
        } else if (isdigit(c)) {
            num_digits++;
        } else {
            num_special_chars++;
        }
    }

    if (num_uppercase < 1) {
        printf("Password must contain at least one uppercase letter.\n");
        return false;
    }

    if (num_lowercase < 1) {
        printf("Password must contain at least one lowercase letter.\n");
        return false;
    }

    if (num_digits < 1) {
        printf("Password must contain at least one digit.\n");
        return false;
    }

    if (num_special_chars < 1) {
        printf("Password must contain at least one special character.\n");
        return false;
    }

    return true;
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    if (is_password_strong(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}