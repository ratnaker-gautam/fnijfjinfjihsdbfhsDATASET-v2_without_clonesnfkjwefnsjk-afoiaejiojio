//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: calm
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length, i;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    if (length < 8) {
        printf("Password is too short.\n");
        return 1;
    }

    if (length > 20) {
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

    for (i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            printf("Password must not contain numbers.\n");
            return 1;
        }
        if (isupper(password[i])) {
            printf("Password must contain at least one uppercase letter.\n");
            return 1;
        }
        if (islower(password[i])) {
            printf("Password must contain at least one lowercase letter.\n");
            return 1;
        }
    }

    printf("Password is strong.\n");
    return 0;
}