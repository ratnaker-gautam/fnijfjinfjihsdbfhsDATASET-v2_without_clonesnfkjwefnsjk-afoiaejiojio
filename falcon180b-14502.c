//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: protected
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 32

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];
    int length;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH + 1, stdin);
    length = strlen(password);

    if (length < MIN_PASSWORD_LENGTH || length > MAX_PASSWORD_LENGTH) {
        printf("Password length must be between %d and %d characters\n", MIN_PASSWORD_LENGTH, MAX_PASSWORD_LENGTH);
        return 1;
    }

    if (!isalpha(password[0])) {
        printf("Password must begin with a letter\n");
        return 1;
    }

    int uppercase = 0;
    int lowercase = 0;
    int numbers = 0;
    int special = 0;

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase = 1;
        } else if (islower(password[i])) {
            lowercase = 1;
        } else if (isdigit(password[i])) {
            numbers = 1;
        } else if (!isalnum(password[i])) {
            special = 1;
        }
    }

    if (!uppercase) {
        printf("Password must contain at least one uppercase letter\n");
        return 1;
    }

    if (!lowercase) {
        printf("Password must contain at least one lowercase letter\n");
        return 1;
    }

    if (!numbers) {
        printf("Password must contain at least one number\n");
        return 1;
    }

    if (!special) {
        printf("Password must contain at least one special character\n");
        return 1;
    }

    printf("Password is strong\n");
    return 0;
}