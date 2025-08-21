//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>

#define MAX_PASSWORD_LENGTH 255

typedef struct PasswordStrengthChecker {
    char password[MAX_PASSWORD_LENGTH];
    int strength;
    int valid;
    char message[255];
} PasswordStrengthChecker;

int main() {
    PasswordStrengthChecker ps_checker;

    printf("Enter your password: ");
    gets(ps_checker.password);

    ps_checker.strength = calculate_password_strength(ps_checker.password);
    ps_checker.valid = is_password_valid(ps_checker.strength);

    if (ps_checker.valid) {
        printf("Password is valid.\n");
    } else {
        printf("Password is not valid. Please try again.\n");
    }

    return 0;
}

int calculate_password_strength(char *password) {
    int strength = 0;

    for (int i = 0; password[i] != '\0'; i++) {
        if (isupper(password[i])) {
            strength++;
        }
        if (islower(password[i])) {
            strength++;
        }
        if (isdigit(password[i])) {
            strength++;
        }
        if (ispunct(password[i])) {
            strength++;
        }
    }

    return strength;
}

int is_password_valid(int strength) {
    if (strength >= 8) {
        return 1;
    } else {
        return 0;
    }
}