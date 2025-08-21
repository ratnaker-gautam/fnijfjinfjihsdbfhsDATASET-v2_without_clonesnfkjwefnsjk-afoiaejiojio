//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 32

int main() {
    char password[MAX_LENGTH];
    int length, i;

    printf("Enter your password: ");
    fgets(password, MAX_LENGTH, stdin);
    length = strlen(password);

    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        printf("Password length must be between %d and %d characters.\n", MIN_LENGTH, MAX_LENGTH);
        return 1;
    }

    int has_uppercase = 0, has_lowercase = 0, has_number = 0, has_special = 0;

    for (i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isdigit(password[i])) {
            has_number = 1;
        } else if (strchr("!@#$%^&*()", password[i])!= NULL) {
            has_special = 1;
        }
    }

    if (!has_uppercase ||!has_lowercase ||!has_number ||!has_special) {
        printf("Password must contain at least one uppercase letter, one lowercase letter, one number, and one special character.\n");
        return 1;
    }

    int consecutive_chars = 0;

    for (i = 0; i < length - 1; i++) {
        if (password[i] == password[i + 1]) {
            consecutive_chars++;
        }
    }

    if (consecutive_chars >= 3) {
        printf("Password must not have more than two consecutive characters.\n");
        return 1;
    }

    printf("Password is strong enough.\n");
    return 0;
}