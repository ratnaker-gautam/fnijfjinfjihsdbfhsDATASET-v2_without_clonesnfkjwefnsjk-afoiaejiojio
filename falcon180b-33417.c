//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: synchronous
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PASSWORD_LENGTH 50

typedef struct {
    char password[MAX_PASSWORD_LENGTH + 1];
    int length;
} Password;

// Function to generate a random password
void generate_password(Password *password) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    srand(time(NULL));
    int i;
    for (i = 0; i < password->length; i++) {
        password->password[i] = charset[rand() % strlen(charset)];
    }
    password->password[i] = '\0';
}

// Function to check the strength of a password
int check_password_strength(Password *password) {
    int strength = 0;
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special = 0;

    char *p;
    for (p = password->password; *p!= '\0'; p++) {
        if (isupper(*p)) {
            has_uppercase = 1;
        } else if (islower(*p)) {
            has_lowercase = 1;
        } else if (isdigit(*p)) {
            has_number = 1;
        } else if (strchr("!@#$%^&*()_+", *p)!= NULL) {
            has_special = 1;
        }
    }

    if (password->length >= 8) {
        strength++;
    }
    if (has_uppercase && has_lowercase) {
        strength++;
    }
    if (has_number && has_special) {
        strength++;
    }

    return strength;
}

int main() {
    Password password;
    password.length = 8;
    generate_password(&password);
    printf("Generated password: %s\n", password.password);
    printf("Password strength: %d\n", check_password_strength(&password));

    return 0;
}