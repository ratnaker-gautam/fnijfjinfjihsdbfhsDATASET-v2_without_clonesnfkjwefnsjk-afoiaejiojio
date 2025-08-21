//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PASS_LENGTH 256

typedef struct {
    char password[MAX_PASS_LENGTH];
    int strength;
} PasswordStruct;

int main() {
    PasswordStruct userPass;
    char input[MAX_PASS_LENGTH];

    printf("Montague and Capulet, unite in the strength of your password!\n");
    printf("Enter a password: ");

    fgets(userPass.password, MAX_PASS_LENGTH, stdin);

    userPass.strength = calculatePasswordStrength(userPass.password);

    switch (userPass.strength) {
        case 0:
            printf("Your password is as weak as a feather in the wind.\n");
            break;
        case 1:
            printf("Your password is as strong as a rope, but could be improved.\n");
            break;
        case 2:
            printf("Your password is as mighty as a lion, good enough for most.\n");
            break;
        case 3:
            printf("Your password is as powerful as a dragon, very strong.\n");
            break;
        default:
            printf("Your password is invalid.\n");
            break;
    }

    return 0;
}

int calculatePasswordStrength(char *password) {
    int length = strlen(password);
    int strength = 0;

    if (length >= 8) {
        strength++;
    }

    if (hasUppercase(password)) {
        strength++;
    }

    if (hasNumber(password)) {
        strength++;
    }

    if (hasSymbol(password)) {
        strength++;
    }

    return strength;
}

int hasUppercase(char *password) {
    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            return 1;
        }
    }

    return 0;
}

int hasNumber(char *password) {
    for (int i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            return 1;
        }
    }

    return 0;
}

int hasSymbol(char *password) {
    for (int i = 0; i < strlen(password); i++) {
        if (!isalnum(password[i])) {
            return 1;
        }
    }

    return 0;
}