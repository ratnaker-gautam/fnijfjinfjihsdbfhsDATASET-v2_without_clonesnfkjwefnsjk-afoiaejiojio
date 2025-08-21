//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: high level of detail
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 32
#define MIN_LOWER 1
#define MIN_UPPER 1
#define MIN_NUMBER 1
#define MIN_SPECIAL 1

int check_password(char *password);

int main() {
    char password[MAX_LENGTH + 1];
    int length, i;

    printf("Enter your password: ");
    fgets(password, MAX_LENGTH + 1, stdin);
    length = strlen(password);

    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        printf("Password length must be between %d and %d characters.\n", MIN_LENGTH, MAX_LENGTH);
        return 1;
    }

    for (i = 0; i < length; i++) {
        if (!isalnum(password[i]) && password[i]!= '!' && password[i]!= '@' && password[i]!= '#' && password[i]!= '$' && password[i]!= '%' && password[i]!= '&' && password[i]!= '*') {
            printf("Invalid character in password.\n");
            return 1;
        }
    }

    if (check_password(password) == 0) {
        printf("Password is too weak.\n");
        return 1;
    }

    printf("Password is strong.\n");
    return 0;
}

int check_password(char *password) {
    int has_lower = 0, has_upper = 0, has_number = 0, has_special = 0, length = strlen(password);

    if (length < MIN_LENGTH) {
        return 0;
    }

    if (length <= 8) {
        return 1;
    }

    if (length > 8 && length <= 12) {
        if (!has_lower) {
            return 0;
        }
    }

    if (length > 12 && length <= 16) {
        if (!has_lower ||!has_upper) {
            return 0;
        }
    }

    if (length > 16) {
        if (!has_lower ||!has_upper ||!has_number ||!has_special) {
            return 0;
        }
    }

    if (has_lower && has_upper && has_number && has_special) {
        return 1;
    }

    return 0;
}