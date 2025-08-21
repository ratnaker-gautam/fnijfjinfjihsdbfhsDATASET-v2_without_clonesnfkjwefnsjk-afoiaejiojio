//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 100
#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_ATTEMPTS 3

int is_valid_password(const char *password) {
    int length = strlen(password);
    if (length < MIN_PASSWORD_LENGTH || length > MAX_PASSWORD_LENGTH) {
        return 0;
    }
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special = 0;
    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (isalpha(c)) {
            has_uppercase |= isupper(c);
            has_lowercase |= islower(c);
        } else if (isdigit(c)) {
            has_digit = 1;
        } else {
            has_special = 1;
        }
    }
    return (has_uppercase && has_lowercase && has_digit && has_special);
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int attempts = 0;
    while (attempts < MAX_PASSWORD_ATTEMPTS) {
        printf("Enter a password: ");
        fgets(password, MAX_PASSWORD_LENGTH, stdin);
        if (is_valid_password(password)) {
            printf("Password is valid.\n");
            break;
        } else {
            printf("Password is not valid. Please try again.\n");
            attempts++;
        }
    }
    if (attempts == MAX_PASSWORD_ATTEMPTS) {
        printf("Maximum attempts reached. Exiting.\n");
        return 1;
    }
    return 0;
}