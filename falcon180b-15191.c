//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 32

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];
    int length;
    int strength = 0;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH + 1, stdin);
    length = strlen(password);

    if (length < MIN_PASSWORD_LENGTH) {
        printf("Password is too short.\n");
        return 1;
    }

    if (length > MAX_PASSWORD_LENGTH) {
        printf("Password is too long.\n");
        return 1;
    }

    if (!isalpha(password[0])) {
        printf("Password must start with a letter.\n");
        return 1;
    }

    if (!isalpha(password[length - 1])) {
        printf("Password must end with a letter.\n");
        return 1;
    }

    if (strspn(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") == 0) {
        printf("Password must contain at least one uppercase letter.\n");
        return 1;
    }

    if (strspn(password, "abcdefghijklmnopqrstuvwxyz") == 0) {
        printf("Password must contain at least one lowercase letter.\n");
        return 1;
    }

    if (strspn(password, "0123456789") == 0) {
        printf("Password must contain at least one number.\n");
        return 1;
    }

    if (strspn(password, "!@#$%^&*()_+") == 0) {
        printf("Password must contain at least one special character.\n");
        return 1;
    }

    strength = 1;
    if (length >= 12) {
        strength++;
    }

    if (strspn(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") &&
        strspn(password, "abcdefghijklmnopqrstuvwxyz") &&
        strspn(password, "0123456789") &&
        strspn(password, "!@#$%^&*()_+")) {
        strength++;
    }

    printf("Password strength: %d\n", strength);

    return 0;
}