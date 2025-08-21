//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: retro
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 100
#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_ATTEMPTS 5

void generate_password(char *password);
int check_password_strength(char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int attempts = 0;
    int password_strength;

    do {
        attempts++;
        printf("Password Strength Checker\n\n");
        printf("Enter a password: ");
        fgets(password, MAX_PASSWORD_LENGTH, stdin);
        password[strcspn(password, "\n")] = '\0';

        password_strength = check_password_strength(password);

        if (password_strength == 1) {
            printf("Password is too weak. Please try again.\n");
        } else if (password_strength == 2) {
            printf("Password is weak. Please try again.\n");
        } else if (password_strength == 3) {
            printf("Password is strong.\n");
        } else if (password_strength == 4) {
            printf("Password is very strong.\n");
        } else {
            printf("Invalid password.\n");
        }

    } while (password_strength!= 3 && password_strength!= 4 && attempts < MAX_PASSWORD_ATTEMPTS);

    return 0;
}

void generate_password(char *password) {
    int i, j;
    char chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    int len = strlen(chars);

    for (i = 0; i < MAX_PASSWORD_LENGTH; i++) {
        do {
            j = rand() % len;
        } while (!isalpha(chars[j]) &&!isdigit(chars[j]) &&!ispunct(chars[j]));

        password[i] = chars[j];
    }

    password[MAX_PASSWORD_LENGTH - 1] = '\0';
}

int check_password_strength(char *password) {
    int length = strlen(password);
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special = 0;

    if (length < MIN_PASSWORD_LENGTH) {
        return 0;
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isdigit(password[i])) {
            has_number = 1;
        } else if (!isalpha(password[i]) &&!isdigit(password[i])) {
            has_special = 1;
        }
    }

    if (has_uppercase && has_lowercase && has_number && has_special) {
        return 4;
    } else if (has_uppercase && has_lowercase && has_number) {
        return 3;
    } else if (has_uppercase && has_lowercase) {
        return 2;
    } else if (has_uppercase || has_lowercase || has_number) {
        return 1;
    } else {
        return 0;
    }
}