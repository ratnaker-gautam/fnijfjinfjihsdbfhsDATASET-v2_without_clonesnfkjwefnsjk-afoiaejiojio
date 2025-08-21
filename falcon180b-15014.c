//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 32

bool is_password_valid(char* password) {
    int length = strlen(password);
    if (length < MIN_PASSWORD_LENGTH || length > MAX_PASSWORD_LENGTH) {
        return false;
    }

    bool has_uppercase = false;
    bool has_lowercase = false;
    bool has_number = false;
    bool has_special_char = false;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (isalpha(c)) {
            if (isupper(c)) {
                has_uppercase = true;
            } else {
                has_lowercase = true;
            }
        } else if (isdigit(c)) {
            has_number = true;
        } else {
            has_special_char = true;
        }
    }

    if (!has_uppercase) {
        return false;
    }

    if (!has_lowercase) {
        return false;
    }

    if (!has_number) {
        return false;
    }

    if (!has_special_char) {
        return false;
    }

    return true;
}

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH + 1, stdin);

    if (is_password_valid(password)) {
        printf("Password is valid.\n");
    } else {
        printf("Password is not valid.\n");
    }

    return 0;
}