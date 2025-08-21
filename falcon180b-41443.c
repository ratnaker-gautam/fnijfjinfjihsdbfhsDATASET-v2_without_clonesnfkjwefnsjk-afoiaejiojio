//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Donald Knuth
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 32
#define PASSWORD_CHARS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()_-=+[{]}\\|;:'\",<.>/?`~"
#define PASSWORD_LENGTH (sizeof(PASSWORD_CHARS) - 1)

typedef struct {
    char *password;
    int length;
} Password;

Password generatePassword() {
    Password password;

    password.password = malloc(MAX_LENGTH * sizeof(char));
    if (password.password == NULL) {
        fprintf(stderr, "Error: Could not allocate memory.\n");
        exit(1);
    }

    password.length = rand() % (MAX_LENGTH - MIN_LENGTH + 1) + MIN_LENGTH;

    for (int i = 0; i < password.length; i++) {
        password.password[i] = PASSWORD_CHARS[rand() % PASSWORD_LENGTH];
    }

    password.password[password.length] = '\0';

    return password;
}

int main() {
    srand(time(NULL));

    char input[MAX_LENGTH];
    Password password;

    do {
        printf("Enter a password: ");
        fgets(input, MAX_LENGTH, stdin);

        password = generatePassword();

        if (strcmp(input, password.password) == 0) {
            printf("Password is correct.\n");
        } else {
            printf("Password is incorrect.\n");
        }

        printf("Would you like to try again? (y/n): ");
        fgets(input, MAX_LENGTH, stdin);
    } while (strcmp(input, "y") == 0);

    free(password.password);

    return 0;
}