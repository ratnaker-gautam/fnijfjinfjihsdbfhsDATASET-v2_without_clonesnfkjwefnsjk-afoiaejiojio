//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: active
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_TRIES 3

int check_password_strength(char *password) {
    int length = strlen(password);
    int has_digit = 0, has_upper = 0, has_lower = 0;
    int consecutive_identical = 0;

    if (length < MIN_LENGTH) {
        return 0;
    }

    for (int i = 0; password[i]; i++) {
        if (isdigit(password[i])) {
            has_digit = 1;
        } else if (isupper(password[i])) {
            has_upper = 1;
        } else if (islower(password[i])) {
            has_lower = 1;
        }

        if (i > 0 && password[i] == password[i - 1]) {
            consecutive_identical++;
            if (!isdigit(password[i - 1])) {
                break;
            }
        } else {
            consecutive_identical = 0;
        }
    }

    if (!has_digit || !has_upper || !has_lower) {
        return 0;
    }

    return consecutive_identical > 1 ? 2 : 1;
}

int main() {
    char password[128];
    int tries = MAX_TRIES;

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    while (check_password_strength(password) == 0 && tries > 0) {
        printf("Password does not meet the minimum requirements.\n");
        printf("Enter a new password: ");
        fgets(password, sizeof(password), stdin);
        password[strcspn(password, "\n")] = '\0';
        tries--;
    }

    if (check_password_strength(password) > 0) {
        printf("Congratulations! Your password is secure.\n");
    } else {
        printf("Failed to create a secure password. Please try again.\n");
    }

    return 0;
}