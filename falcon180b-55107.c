//Falcon-180B DATASET v1.0 Category: Secure Password Generator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PASSWORD_LENGTH 12

void generatePassword(char* password);

int main(void) {
    char password[PASSWORD_LENGTH + 1];
    srand(time(NULL));
    generatePassword(password);
    printf("Generated password: %s\n", password);
    return 0;
}

void generatePassword(char* password) {
    const char validCharacters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                                     "abcdefghijklmnopqrstuvwxyz"
                                     "0123456789"
                                     "!@#$%^&*()_-+=[]{}|;:,.<>/?~`";
    const int numValidCharacters = sizeof(validCharacters) - 1;

    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        int randomIndex = rand() % numValidCharacters;
        password[i] = validCharacters[randomIndex];
    }

    // Ensure at least one uppercase letter, one lowercase letter, one number, and one special character
    int hasUppercase = 0;
    int hasLowercase = 0;
    int hasNumber = 0;
    int hasSpecial = 0;

    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        if (isupper(password[i])) {
            hasUppercase = 1;
        }
        else if (islower(password[i])) {
            hasLowercase = 1;
        }
        else if (isdigit(password[i])) {
            hasNumber = 1;
        }
        else {
            hasSpecial = 1;
        }
    }

    // If any of the requirements are not met, regenerate the password
    while (!hasUppercase ||!hasLowercase ||!hasNumber ||!hasSpecial) {
        for (int i = 0; i < PASSWORD_LENGTH; i++) {
            int randomIndex = rand() % numValidCharacters;
            password[i] = validCharacters[randomIndex];
        }

        hasUppercase = 0;
        hasLowercase = 0;
        hasNumber = 0;
        hasSpecial = 0;

        for (int i = 0; i < PASSWORD_LENGTH; i++) {
            if (isupper(password[i])) {
                hasUppercase = 1;
            }
            else if (islower(password[i])) {
                hasLowercase = 1;
            }
            else if (isdigit(password[i])) {
                hasNumber = 1;
            }
            else {
                hasSpecial = 1;
            }
        }
    }
}