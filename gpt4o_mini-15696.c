//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define CHARS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()-_=+[]{}|;:,.<>?/"
#define NUM_CHARS strlen(CHARS)
#define MAX_TRIES 100

void generate_password(char *password) {
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        int random_index = rand() % NUM_CHARS;
        password[i] = CHARS[random_index];
    }
    password[PASSWORD_LENGTH] = '\0';  // Null-terminate the string
}

int validate_password(const char *password) {
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        if (password[i] >= 'A' && password[i] <= 'Z') has_upper = 1;
        else if (password[i] >= 'a' && password[i] <= 'z') has_lower = 1;
        else if (password[i] >= '0' && password[i] <= '9') has_digit = 1;
        else has_special = 1;  // If it's not alphanumeric, it's special
    }

    return has_upper && has_lower && has_digit && has_special;
}

int main() {
    srand(time(NULL));  // Seed the random number generator
    char password[PASSWORD_LENGTH + 1];
    int attempts = 0;

    printf("Welcome to the Secure Password Generator!\n");
    printf("We will generate a password that meets security requirements.\n");

    while (attempts < MAX_TRIES) {
        generate_password(password);

        if (validate_password(password)) {
            printf("Your secure password is: %s\n", password);
            break;
        } else {
            attempts++;
        }
    }

    if (attempts == MAX_TRIES) {
        printf("Couldn't generate a secure password after %d attempts. Try again!\n", MAX_TRIES);
    }

    return 0;
}