//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: complete
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define PASSWORD_MAX_LENGTH 256

typedef enum PasswordStrength {
    Weak,
    Moderate,
    Strong,
    VeryStrong
} PasswordStrength;

int calculatePasswordStrength(char *password) {
    int length = strlen(password);
    int hasUppercase = 0, hasLowercase = 0, hasNumber = 0, hasSymbol = 0;

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUppercase = 1;
        } else if (islower(password[i])) {
            hasLowercase = 1;
        } else if (isdigit(password[i])) {
            hasNumber = 1;
        } else if (ispunct(password[i])) {
            hasSymbol = 1;
        }
    }

    if (length < 8) {
        return Weak;
    } else if (hasUppercase && hasLowercase && hasNumber) {
        return Strong;
    } else if (hasUppercase || hasLowercase || hasNumber) {
        return Moderate;
    } else {
        return Weak;
    }
}

int main() {
    char password[PASSWORD_MAX_LENGTH];
    int strength;

    printf("Enter your password: ");
    fgets(password, PASSWORD_MAX_LENGTH, stdin);

    strength = calculatePasswordStrength(password);

    switch (strength) {
        case Weak:
            printf("Your password is weak. Please use a stronger password.\n");
            break;
        case Moderate:
            printf("Your password is moderate. It could be improved.\n");
            break;
        case Strong:
            printf("Your password is strong. It is difficult to crack.\n");
            break;
        case VeryStrong:
            printf("Your password is very strong. It is extremely difficult to crack.\n");
            break;
    }

    return 0;
}