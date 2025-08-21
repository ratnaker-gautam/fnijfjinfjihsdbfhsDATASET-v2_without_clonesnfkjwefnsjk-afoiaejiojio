//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: genious
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_PASSWORD_LENGTH 100

typedef struct {
    char *password;
    int strength;
} PasswordStrength;

bool isPasswordValid(char *password) {
    int length = strlen(password);
    if (length < 8) {
        return false;
    }
    int hasUpperCase = false;
    int hasLowerCase = false;
    int hasNumber = false;
    int hasSpecialChar = false;
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUpperCase = true;
        } else if (islower(password[i])) {
            hasLowerCase = true;
        } else if (isdigit(password[i])) {
            hasNumber = true;
        } else {
            hasSpecialChar = true;
        }
    }
    return hasUpperCase && hasLowerCase && hasNumber && hasSpecialChar;
}

int getPasswordStrength(char *password) {
    int strength = 0;
    if (isPasswordValid(password)) {
        strength += 1;
        if (strlen(password) >= 12) {
            strength += 1;
        }
        if (strlen(password) >= 16) {
            strength += 1;
        }
        if (strlen(password) >= 20) {
            strength += 1;
        }
    }
    return strength;
}

void printPasswordStrength(int strength) {
    if (strength == 0) {
        printf("Weak\n");
    } else if (strength == 1) {
        printf("Fair\n");
    } else if (strength == 2) {
        printf("Good\n");
    } else if (strength == 3) {
        printf("Strong\n");
    } else if (strength == 4) {
        printf("Very Strong\n");
    }
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    PasswordStrength passwordStrength = {
       .password = password,
       .strength = getPasswordStrength(password)
    };
    printPasswordStrength(passwordStrength.strength);
    return 0;
}