//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: scalable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 32
#define MAX_ATTEMPTS 3

int isValidPassword(char *password);
void generatePassword(char *password);

int main() {
    char password[MAX_LENGTH + 1];
    int attempts = 0;

    do {
        printf("Enter a password: ");
        fgets(password, MAX_LENGTH + 1, stdin);
        attempts++;
    } while (!isValidPassword(password) && attempts < MAX_ATTEMPTS);

    if (isValidPassword(password)) {
        printf("Password is valid.\n");
    } else {
        printf("Password is invalid.\n");
    }

    return 0;
}

int isValidPassword(char *password) {
    int length = strlen(password);

    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        return 0;
    }

    int hasDigit = 0;
    int hasUpper = 0;
    int hasLower = 0;
    int hasSpecial = 0;

    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            hasDigit = 1;
        } else if (isupper(password[i])) {
            hasUpper = 1;
        } else if (islower(password[i])) {
            hasLower = 1;
        } else if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%' || password[i] == '^' || password[i] == '&' || password[i] == '*') {
            hasSpecial = 1;
        }
    }

    if (hasDigit && hasUpper && hasLower && hasSpecial) {
        return 1;
    } else {
        return 0;
    }
}

void generatePassword(char *password) {
    int length = strlen(password);

    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i]) && password[i]!= '!' && password[i]!= '@' && password[i]!= '#' && password[i]!= '$' && password[i]!= '%' && password[i]!= '^' && password[i]!= '&' && password[i]!= '*') {
            password[i] = '*';
        }
    }
}