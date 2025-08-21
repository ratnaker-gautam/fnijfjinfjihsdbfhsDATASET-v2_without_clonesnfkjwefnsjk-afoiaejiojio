//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length, i;

    printf("Enter password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    if (length < 8) {
        printf("Password too short\n");
        return 1;
    }

    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special = 0;

    for (i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else {
            has_special = 1;
        }
    }

    if (!has_uppercase) {
        printf("Password must contain at least one uppercase letter\n");
        return 1;
    }

    if (!has_lowercase) {
        printf("Password must contain at least one lowercase letter\n");
        return 1;
    }

    if (!has_digit) {
        printf("Password must contain at least one digit\n");
        return 1;
    }

    if (!has_special) {
        printf("Password must contain at least one special character\n");
        return 1;
    }

    printf("Password is strong\n");
    return 0;
}