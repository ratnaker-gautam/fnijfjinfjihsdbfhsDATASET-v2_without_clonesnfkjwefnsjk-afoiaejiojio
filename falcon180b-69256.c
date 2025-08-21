//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20
#define MAX_ATTEMPTS 3

int check_password(char *password) {
    int length = strlen(password);
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special = 0;

    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        return 0;
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else if (!isalnum(password[i])) {
            has_special = 1;
        }
    }

    if (!has_uppercase ||!has_lowercase ||!has_digit ||!has_special) {
        return 0;
    }

    return 1;
}

int main() {
    char password[MAX_LENGTH];
    int attempts = 0;
    int strength = 0;

    while (1) {
        printf("Enter a password: ");
        fgets(password, MAX_LENGTH, stdin);
        password[strcspn(password, "\n")] = '\0';

        strength = check_password(password);

        if (strength == 1) {
            printf("Password is strong.\n");
            break;
        } else {
            printf("Password is weak. Please try again.\n");
            attempts++;

            if (attempts >= MAX_ATTEMPTS) {
                printf("Maximum attempts reached. Exiting...\n");
                return 1;
            }
        }
    }

    return 0;
}