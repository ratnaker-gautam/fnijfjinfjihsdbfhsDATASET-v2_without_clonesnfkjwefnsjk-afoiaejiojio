//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 64

typedef struct {
    int length;
    int uppercase;
    int lowercase;
    int digit;
    int special;
} PasswordStrength;

PasswordStrength check_password_strength(char *password) {
    PasswordStrength result = {0};
    int i;

    for (i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            result.uppercase = 1;
        } else if (islower(password[i])) {
            result.lowercase = 1;
        } else if (isdigit(password[i])) {
            result.digit = 1;
        } else if (ispunct(password[i])) {
            result.special = 1;
        }
    }

    result.length = strlen(password);

    return result;
}

void print_password_strength(PasswordStrength strength) {
    printf("Password Strength:\n");
    printf("--------------------\n");
    printf("Length: %d\n", strength.length);
    if (strength.uppercase) {
        printf("Uppercase letters: Yes\n");
    } else {
        printf("Uppercase letters: No\n");
    }
    if (strength.lowercase) {
        printf("Lowercase letters: Yes\n");
    } else {
        printf("Lowercase letters: No\n");
    }
    if (strength.digit) {
        printf("Digits: Yes\n");
    } else {
        printf("Digits: No\n");
    }
    if (strength.special) {
        printf("Special characters: Yes\n");
    } else {
        printf("Special characters: No\n");
    }
}

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter a password to check its strength:\n");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    PasswordStrength strength = check_password_strength(password);
    print_password_strength(strength);

    return 0;
}