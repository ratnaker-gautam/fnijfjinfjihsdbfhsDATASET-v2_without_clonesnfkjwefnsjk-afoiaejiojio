//Falcon-180B DATASET v1.0 Category: Secure Password Generator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define LENGTH 12
#define MAX_TRIES 1000
#define ALPHABET "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+~`|}{[]\:;?><,./-="

int main(int argc, char *argv[]) {
    char password[LENGTH + 1];
    int tries = 0;
    int i;

    srand(time(NULL));

    while (tries < MAX_TRIES) {
        for (i = 0; i < LENGTH; i++) {
            password[i] = ALPHABET[rand() % strlen(ALPHABET)];
        }
        password[LENGTH] = '\0';

        if (is_password_strong(password)) {
            printf("Generated password: %s\n", password);
            break;
        }

        tries++;
    }

    if (tries == MAX_TRIES) {
        printf("Could not generate a strong password after %d tries.\n", MAX_TRIES);
    }

    return 0;
}

int is_password_strong(char *password) {
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special = 0;

    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isdigit(password[i])) {
            has_number = 1;
        } else {
            has_special = 1;
        }
    }

    return has_uppercase && has_lowercase && has_number && has_special;
}