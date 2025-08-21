//Falcon-180B DATASET v1.0 Category: Secure Password Generator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PASSWORD_LENGTH 20
#define MAX_PASSWORD_ATTEMPTS 10

int generate_password(char *password, int length) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+-=[]{}|;':\",./<>?";
    int charset_length = sizeof(charset) - 1;
    int i, j;

    for (i = 0; i < length; i++) {
        do {
            j = rand() % charset_length;
        } while (password[i]!= '\0' && password[i] == charset[j]);

        password[i] = charset[j];
    }

    password[length] = '\0';
    return 0;
}

int check_password_strength(char *password) {
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special = 0;
    int length = strlen(password);

    for (int i = 0; i < length; i++) {
        if (password[i] >= 'A' && password[i] <= 'Z') {
            has_uppercase = 1;
        } else if (password[i] >= 'a' && password[i] <= 'z') {
            has_lowercase = 1;
        } else if (password[i] >= '0' && password[i] <= '9') {
            has_number = 1;
        } else {
            has_special = 1;
        }
    }

    if (has_uppercase && has_lowercase && has_number && has_special) {
        return 1;
    } else {
        return 0;
    }
}

int main(void) {
    char password[MAX_PASSWORD_LENGTH];
    int attempts = 0;

    srand(time(NULL));

    while (attempts < MAX_PASSWORD_ATTEMPTS) {
        generate_password(password, MAX_PASSWORD_LENGTH);

        if (check_password_strength(password)) {
            printf("Generated password: %s\n", password);
            break;
        } else {
            attempts++;
        }
    }

    return 0;
}