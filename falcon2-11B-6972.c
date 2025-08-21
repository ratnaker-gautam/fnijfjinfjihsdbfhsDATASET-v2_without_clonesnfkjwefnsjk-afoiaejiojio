//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: peaceful
#include <stdio.h>
#include <string.h>

int is_weak_password(char* password) {
    int min_length = 8;
    int min_uppercase = 1;
    int min_lowercase = 1;
    int min_digit = 1;
    int min_special = 1;

    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special = 0;

    int length = strlen(password);

    if (length < min_length) {
        return 0;
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else if (isalnum(password[i])) {
            has_special = 1;
        }
    }

    if (has_uppercase && has_lowercase && has_digit && has_special) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char password[256];
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    if (is_weak_password(password)) {
        printf("Your password is weak!\n");
    } else {
        printf("Your password is strong!\n");
    }

    return 0;
}