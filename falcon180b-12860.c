//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: complex
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PASSWORD_LENGTH 64
#define MIN_PASSWORD_LENGTH 8
#define MAX_ATTEMPTS 5

int is_valid_password(char *password);
int get_password(char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int attempts = 0;

    srand(time(NULL));

    while (attempts < MAX_ATTEMPTS) {
        printf("Enter a password: ");
        get_password(password);

        if (is_valid_password(password)) {
            printf("Password is valid.\n");
            break;
        } else {
            printf("Password is not valid.\n");
            attempts++;
        }
    }

    return 0;
}

int is_valid_password(char *password) {
    int length = strlen(password);

    if (length < MIN_PASSWORD_LENGTH || length > MAX_PASSWORD_LENGTH) {
        return 0;
    }

    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special_character = 0;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);

        if (isalpha(c)) {
            if (isupper(c)) {
                has_uppercase = 1;
            } else {
                has_lowercase = 1;
            }
        } else if (isdigit(c)) {
            has_digit = 1;
        } else {
            has_special_character = 1;
        }
    }

    if (!has_uppercase ||!has_lowercase ||!has_digit ||!has_special_character) {
        return 0;
    }

    return 1;
}

int get_password(char *password) {
    printf("Enter password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    int length = strlen(password);

    if (length > 0 && password[length - 1] == '\n') {
        password[--length] = '\0';
    }

    return length;
}