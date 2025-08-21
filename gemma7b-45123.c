//Gemma-7B DATASET v1.0 Category: Secure Password Generator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PASSWD_LEN 25

typedef struct Secret {
    char password[MAX_PASSWD_LEN];
    int strength;
} Secret;

Secret generate_secret() {
    Secret secret;

    // Seed the random number generator
    srand(time(NULL));

    // Generate a random password
    secret.password[0] = rand() % 26 + 65;
    for (int i = 1; i < MAX_PASSWD_LEN; i++) {
        secret.password[i] = rand() % 3 + 48;
    }

    // Calculate the password strength
    secret.strength = calculate_strength(secret.password);

    return secret;
}

int calculate_strength(char *password) {
    int strength = 0;

    // Check for uppercase letters
    for (int i = 0; password[i] != '\0'; i++) {
        if (password[i] >= 65 && password[i] <= 90) {
            strength++;
        }
    }

    // Check for lowercase letters
    for (int i = 0; password[i] != '\0'; i++) {
        if (password[i] >= 97 && password[i] <= 122) {
            strength++;
        }
    }

    // Check for numbers
    for (int i = 0; password[i] != '\0'; i++) {
        if (password[i] >= 48 && password[i] <= 57) {
            strength++;
        }
    }

    // Check for symbols
    for (int i = 0; password[i] != '\0'; i++) {
        if (password[i] >= 33 && password[i] <= 126) {
            strength++;
        }
    }

    return strength;
}

int main() {
    Secret secret = generate_secret();

    // Print the password
    printf("Your secret password is: %s", secret.password);

    // Print the password strength
    printf("\nYour password strength is: %d", secret.strength);

    return 0;
}