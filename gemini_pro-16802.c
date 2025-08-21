//GEMINI-pro DATASET v1.0 Category: Secure Password Generator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PW_LEN 16

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Define the character set for the password
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()";
    int charset_len = strlen(charset);

    // Generate a random password
    char password[PW_LEN + 1];
    for (int i = 0; i < PW_LEN; i++) {
        int index = rand() % charset_len;
        password[i] = charset[index];
    }
    password[PW_LEN] = '\0';

    // Print the generated password
    printf("Generated password: %s\n", password);

    // Check the strength of the password
    int strength = 0;

    // Check for uppercase characters
    for (int i = 0; i < PW_LEN; i++) {
        if (password[i] >= 'A' && password[i] <= 'Z') {
            strength++;
        }
    }

    // Check for lowercase characters
    for (int i = 0; i < PW_LEN; i++) {
        if (password[i] >= 'a' && password[i] <= 'z') {
            strength++;
        }
    }

    // Check for digits
    for (int i = 0; i < PW_LEN; i++) {
        if (password[i] >= '0' && password[i] <= '9') {
            strength++;
        }
    }

    // Check for special characters
    for (int i = 0; i < PW_LEN; i++) {
        if (strchr("!@#$%^&*()", password[i]) != NULL) {
            strength++;
        }
    }

    // Check for repeated characters
    int repeated = 0;
    for (int i = 0; i < PW_LEN; i++) {
        for (int j = i + 1; j < PW_LEN; j++) {
            if (password[i] == password[j]) {
                repeated++;
            }
        }
    }

    // Adjust the strength based on the number of repeated characters
    strength -= repeated;

    // Print the strength of the password
    printf("Password strength: %d\n", strength);

    return 0;
}