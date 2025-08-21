//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: random
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 32

int is_valid_password(char *password) {
    int length = strlen(password);

    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        printf("Password length must be between %d and %d characters\n", MIN_LENGTH, MAX_LENGTH);
        return 0;
    }

    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special_char = 0;

    for (int i = 0; i < length; i++) {
        char c = password[i];

        if (isupper(c)) {
            has_uppercase = 1;
        } else if (islower(c)) {
            has_lowercase = 1;
        } else if (isdigit(c)) {
            has_digit = 1;
        } else if (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '&' || c == '*' || c == '?') {
            has_special_char = 1;
        }
    }

    if (!has_uppercase) {
        printf("Password must contain at least one uppercase letter\n");
        return 0;
    }

    if (!has_lowercase) {
        printf("Password must contain at least one lowercase letter\n");
        return 0;
    }

    if (!has_digit) {
        printf("Password must contain at least one digit\n");
        return 0;
    }

    if (!has_special_char) {
        printf("Password must contain at least one special character (!@#$%&*? )\n");
        return 0;
    }

    printf("Password is valid\n");
    return 1;
}

int main() {
    char password[MAX_LENGTH];

    printf("Enter your password: ");
    scanf("%s", password);

    int result = is_valid_password(password);

    if (result) {
        printf("Password strength: Strong\n");
    } else {
        printf("Password strength: Weak\n");
    }

    return 0;
}