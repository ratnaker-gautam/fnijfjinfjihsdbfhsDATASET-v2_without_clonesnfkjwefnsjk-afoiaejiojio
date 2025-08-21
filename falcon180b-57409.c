//Falcon-180B DATASET v1.0 Category: Secure Password Generator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define PASSWORD_LENGTH 12

// Function to generate a random password
void generate_password(char* password) {
    const char* charset = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()";
    int length = strlen(charset);
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        password[i] = charset[rand() % length];
    }
    password[PASSWORD_LENGTH] = '\0';
}

// Function to check if a password is strong enough
int check_password_strength(const char* password) {
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special = 0;
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isdigit(password[i])) {
            has_number = 1;
        } else if (!isalnum(password[i])) {
            has_special = 1;
        }
    }
    if (has_uppercase && has_lowercase && has_number && has_special) {
        return 1;
    }
    return 0;
}

int main() {
    srand(time(NULL));
    char password[PASSWORD_LENGTH + 1];
    for (int i = 0; i < 100; i++) {
        generate_password(password);
        if (check_password_strength(password)) {
            printf("Strong password: %s\n", password);
        } else {
            printf("Weak password: %s\n", password);
        }
    }
    return 0;
}