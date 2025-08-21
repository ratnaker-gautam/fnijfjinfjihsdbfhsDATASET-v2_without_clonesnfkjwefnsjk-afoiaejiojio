//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define LENGTH 8

int is_valid_password(char *password);
int check_strength(char *password);

int main() {
    char password[LENGTH + 1];
    int strength;

    printf("Enter your password: ");
    fgets(password, LENGTH + 1, stdin);

    strength = check_strength(password);

    if (strength == 0) {
        printf("Weak password. Please choose a stronger one.\n");
    } else if (strength == 1) {
        printf("Average password. Consider adding special characters.\n");
    } else if (strength == 2) {
        printf("Strong password. Good job!\n");
    }

    return 0;
}

int is_valid_password(char *password) {
    int i;
    for (i = 0; i < strlen(password); i++) {
        if (!isalpha(password[i])) {
            return 0;
        }
    }
    return 1;
}

int check_strength(char *password) {
    int length = strlen(password);
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special = 0;

    if (length < LENGTH) {
        return 0;
    }

    if (isalpha(password[0])) {
        has_uppercase = 1;
    }

    if (isalpha(password[length - 1])) {
        has_lowercase = 1;
    }

    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            has_number = 1;
        } else if (!isalpha(password[i])) {
            has_special = 1;
        }
    }

    if (has_uppercase && has_lowercase && has_number && has_special) {
        return 2;
    } else if (has_uppercase && has_lowercase && has_number) {
        return 1;
    } else {
        return 0;
    }
}