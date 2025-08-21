//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#define MIN_PASS_LENGTH 8
#define MAX_PASS_LENGTH 32

int isPasswordStrong(char *password) {
    int length = strlen(password);
    if (length < MIN_PASS_LENGTH || length > MAX_PASS_LENGTH) {
        return 0;
    }
    int hasUppercase = 0;
    int hasLowercase = 0;
    int hasNumber = 0;
    int hasSpecialChar = 0;
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUppercase = 1;
        } else if (islower(password[i])) {
            hasLowercase = 1;
        } else if (isdigit(password[i])) {
            hasNumber = 1;
        } else {
            hasSpecialChar = 1;
        }
    }
    if (hasUppercase && hasLowercase && hasNumber && hasSpecialChar) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    int passwordStrength = 0;
    char password[MAX_PASS_LENGTH];
    srand(time(NULL));
    for (int i = 0; i < MAX_PASS_LENGTH; i++) {
        password[i] = rand() % 26 + 'a';
    }
    password[MAX_PASS_LENGTH-1] = '\0';
    printf("Generated password: %s\n", password);
    if (isPasswordStrong(password)) {
        passwordStrength = 1;
    }
    printf("Password strength: %s\n", passwordStrength? "Strong" : "Weak");
    return 0;
}