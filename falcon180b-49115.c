//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: rigorous
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define PASSWORD_MIN_LENGTH 8
#define PASSWORD_MAX_LENGTH 64

int is_valid_password(char *password) {
    int length = strlen(password);
    if (length < PASSWORD_MIN_LENGTH || length > PASSWORD_MAX_LENGTH) {
        return 0;
    }

    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special = 0;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (isalpha(c)) {
            has_uppercase = has_uppercase || isupper(c);
            has_lowercase = has_lowercase || islower(c);
        } else if (isdigit(c)) {
            has_number = 1;
        } else {
            has_special = 1;
        }
    }

    if (!has_uppercase ||!has_lowercase ||!has_number ||!has_special) {
        return 0;
    }

    return 1;
}

int main() {
    char password[PASSWORD_MAX_LENGTH + 1];
    printf("Enter a password: ");
    fgets(password, PASSWORD_MAX_LENGTH + 1, stdin);
    password[strcspn(password, "\n")] = '\0';

    if (is_valid_password(password)) {
        printf("Password is strong\n");
    } else {
        printf("Password is weak\n");
    }

    return 0;
}