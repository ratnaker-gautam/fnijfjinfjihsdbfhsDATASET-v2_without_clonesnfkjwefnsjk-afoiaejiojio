//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: protected
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20
#define MAX_ERRORS 3

int is_uppercase(char c) {
    return (c >= 'A' && c <= 'Z');
}

int is_lowercase(char c) {
    return (c >= 'a' && c <= 'z');
}

int is_number(char c) {
    return (c >= '0' && c <= '9');
}

int is_special(char c) {
    return (!isalnum(c));
}

int is_valid_password(char *password) {
    int length = strlen(password);
    int uppercase = 0;
    int lowercase = 0;
    int number = 0;
    int special = 0;
    int errors = 0;

    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        printf("Password length must be between %d and %d characters\n", MIN_LENGTH, MAX_LENGTH);
        errors++;
    }

    for (int i = 0; i < length; i++) {
        if (is_uppercase(password[i])) {
            uppercase = 1;
        } else if (is_lowercase(password[i])) {
            lowercase = 1;
        } else if (is_number(password[i])) {
            number = 1;
        } else if (is_special(password[i])) {
            special = 1;
        }
    }

    if (!uppercase) {
        printf("Password must contain at least one uppercase letter\n");
        errors++;
    }

    if (!lowercase) {
        printf("Password must contain at least one lowercase letter\n");
        errors++;
    }

    if (!number) {
        printf("Password must contain at least one number\n");
        errors++;
    }

    if (!special) {
        printf("Password must contain at least one special character\n");
        errors++;
    }

    if (errors > MAX_ERRORS) {
        printf("Too many errors in password\n");
        return 0;
    } else {
        return 1;
    }
}

int main() {
    char password[MAX_LENGTH + 1];

    printf("Enter your password: ");
    fgets(password, MAX_LENGTH + 1, stdin);

    if (is_valid_password(password)) {
        printf("Password is valid\n");
    } else {
        printf("Password is not valid\n");
    }

    return 0;
}