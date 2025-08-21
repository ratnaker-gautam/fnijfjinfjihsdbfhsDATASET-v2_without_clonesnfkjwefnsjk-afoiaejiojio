//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 100
#define MIN_LENGTH 8
#define MAX_NUM_DIGITS 3

int main() {
    char password[MAX_LENGTH];
    int length, num_digits = 0;
    int has_uppercase = 0, has_lowercase = 0, has_special = 0;

    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);

    length = strlen(password);

    if (length < MIN_LENGTH) {
        printf("Password is too short.\n");
        return 1;
    }

    if (length > MAX_LENGTH) {
        printf("Password is too long.\n");
        return 1;
    }

    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            num_digits++;
        } else if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else {
            has_special = 1;
        }
    }

    if (num_digits < 1) {
        printf("Password must contain at least %d digit(s).\n", MAX_NUM_DIGITS);
        return 1;
    }

    if (!has_uppercase) {
        printf("Password must contain at least one uppercase letter.\n");
        return 1;
    }

    if (!has_lowercase) {
        printf("Password must contain at least one lowercase letter.\n");
        return 1;
    }

    if (!has_special) {
        printf("Password must contain at least one special character.\n");
        return 1;
    }

    printf("Password is strong.\n");
    return 0;
}