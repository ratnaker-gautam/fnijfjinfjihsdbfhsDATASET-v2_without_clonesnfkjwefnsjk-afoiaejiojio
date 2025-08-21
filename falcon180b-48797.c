//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: excited
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length = 0;
    int uppercase = 0;
    int lowercase = 0;
    int digit = 0;
    int special = 0;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    if (length < 8) {
        printf("Password should be at least 8 characters long.\n");
        return 1;
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase = 1;
        } else if (islower(password[i])) {
            lowercase = 1;
        } else if (isdigit(password[i])) {
            digit = 1;
        } else if (!isalnum(password[i])) {
            special = 1;
        }
    }

    if (!uppercase) {
        printf("Password should contain at least one uppercase letter.\n");
    }

    if (!lowercase) {
        printf("Password should contain at least one lowercase letter.\n");
    }

    if (!digit) {
        printf("Password should contain at least one digit.\n");
    }

    if (!special) {
        printf("Password should contain at least one special character.\n");
    }

    if (uppercase && lowercase && digit && special) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}