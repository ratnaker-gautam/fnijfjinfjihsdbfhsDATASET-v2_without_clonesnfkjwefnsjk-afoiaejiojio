//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int password_length;
    int password_strength = 0;
    int has_lowercase = 0;
    int has_uppercase = 0;
    int has_number = 0;
    int has_special_char = 0;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    password_length = strlen(password);

    for (int i = 0; i < password_length; i++) {
        if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (isdigit(password[i])) {
            has_number = 1;
        } else if (ispunct(password[i])) {
            has_special_char = 1;
        }
    }

    if (has_lowercase) {
        password_strength++;
    }
    if (has_uppercase) {
        password_strength++;
    }
    if (has_number) {
        password_strength++;
    }
    if (has_special_char) {
        password_strength++;
    }

    switch (password_strength) {
        case 0:
            printf("Password is too weak!\n");
            break;
        case 1:
            printf("Password is weak!\n");
            break;
        case 2:
            printf("Password is good!\n");
            break;
        case 3:
            printf("Password is strong!\n");
            break;
        case 4:
            printf("Password is very strong!\n");
            break;
        default:
            printf("Invalid password!\n");
            break;
    }

    return 0;
}