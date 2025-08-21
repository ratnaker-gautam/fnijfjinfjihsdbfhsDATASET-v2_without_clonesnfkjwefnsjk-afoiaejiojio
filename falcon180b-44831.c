//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: multiplayer
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 1000
#define MIN_LENGTH 8
#define MAX_ATTEMPTS 5

int is_valid_password(char *password);
int main() {
    char password[MAX_LENGTH];
    int attempts_left = MAX_ATTEMPTS;

    printf("Welcome to the Password Strength Checker!\n");

    while (attempts_left > 0) {
        printf("Please enter a password (between %d and %d characters):\n", MIN_LENGTH, MAX_LENGTH);
        fgets(password, MAX_LENGTH, stdin);
        password[strcspn(password, "\n")] = '\0';

        if (is_valid_password(password)) {
            printf("Congratulations! Your password is strong.\n");
            break;
        } else {
            printf("Sorry, your password is too weak. Please try again.\n");
            attempts_left--;
        }
    }

    if (attempts_left == 0) {
        printf("You have exceeded the maximum number of attempts. Goodbye!\n");
    }

    return 0;
}

int is_valid_password(char *password) {
    int length = strlen(password);
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special_char = 0;

    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        return 0;
    }

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isdigit(password[i])) {
            has_number = 1;
        } else if (!isalnum(password[i])) {
            has_special_char = 1;
        }
    }

    if (has_uppercase && has_lowercase && has_number && has_special_char) {
        return 1;
    } else {
        return 0;
    }
}