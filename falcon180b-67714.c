//Falcon-180B DATASET v1.0 Category: Secure Password Generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LENGTH 10

void generatePassword(char* password);

int main(int argc, char* argv[]) {
    char password[LENGTH+1];

    srand(time(NULL));
    generatePassword(password);

    printf("Your password is: %s\n", password);
    return 0;
}

void generatePassword(char* password) {
    const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    int i = 0;

    // First character must be uppercase
    password[i++] = 'A';

    // Add remaining characters randomly
    for (; i < LENGTH; ++i) {
        password[i] = charset[rand() % strlen(charset)];
    }

    // Ensure at least one digit and one special character
    int hasDigit = 0, hasSpecial = 0;
    while (!hasDigit ||!hasSpecial) {
        hasDigit = hasSpecial = 0;
        for (i = 0; i < LENGTH; ++i) {
            if (password[i] >= '0' && password[i] <= '9') {
                hasDigit = 1;
            } else if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%' || password[i] == '^' || password[i] == '&' || password[i] == '*' || password[i] == '(' || password[i] == ')') {
                hasSpecial = 1;
            }
        }
        if (!hasDigit) {
            password[rand() % LENGTH] = '0' + rand() % 10;
        }
        if (!hasSpecial) {
            password[rand() % LENGTH] = "!@#$%^&*()_+"[rand() % 10];
        }
    }

    password[LENGTH] = '\0';
}