//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define PASSWORD_MIN_LENGTH 8
#define PASSWORD_MAX_LENGTH 64

#define PASSWORD_LOWER_CASE 1
#define PASSWORD_UPPER_CASE 2
#define PASSWORD_NUMBER 4
#define PASSWORD_SPECIAL_CHARACTER 8

int is_valid_password(char *password) {
    int length = strlen(password);

    if (length < PASSWORD_MIN_LENGTH || length > PASSWORD_MAX_LENGTH) {
        printf("Error: Password length must be between %d and %d characters.\n", PASSWORD_MIN_LENGTH, PASSWORD_MAX_LENGTH);
        return 0;
    }

    int has_lower_case = 0;
    int has_upper_case = 0;
    int has_number = 0;
    int has_special_character = 0;

    for (int i = 0; i < length; i++) {
        if (isalnum(password[i])) {
            if (isupper(password[i])) {
                has_upper_case = 1;
            } else if (islower(password[i])) {
                has_lower_case = 1;
            } else {
                has_number = 1;
            }
        } else if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' ||
                   password[i] == '%' || password[i] == '&' || password[i] == '*' || password[i] == '?') {
            has_special_character = 1;
        }
    }

    if (!has_lower_case ||!has_upper_case ||!has_number ||!has_special_character) {
        printf("Error: Password must contain at least one lowercase letter, one uppercase letter, one number, and one special character.\n");
        return 0;
    }

    return 1;
}

int main() {
    char password[PASSWORD_MAX_LENGTH];

    printf("Enter password: ");
    fgets(password, PASSWORD_MAX_LENGTH, stdin);

    if (is_valid_password(password)) {
        printf("Password is valid.\n");
    } else {
        printf("Password is invalid.\n");
    }

    return 0;
}