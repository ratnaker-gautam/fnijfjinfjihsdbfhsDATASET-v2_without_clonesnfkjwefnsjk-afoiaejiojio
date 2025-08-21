//MISTRAL-7B DATASET v1.0 Category: Secure Password Generator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PASSWORD_LENGTH 12
#define LOWER_CASE_COUNT 10
#define UPPER_CASE_COUNT 5
#define DIGIT_COUNT 5
#define SPECIAL_CHAR_COUNT 2

// Function to generate a random number
int randomNumber(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random character from a given set
char randomCharacter(int setType) {
    char result;
    switch (setType) {
        case 0: // Lower case
            result = 'a' + randomNumber(0, LOWER_CASE_COUNT - 1);
            break;
        case 1: // Upper case
            result = 'A' + randomNumber(0, UPPER_CASE_COUNT - 1);
            break;
        case 2: // Digits
            result = '0' + randomNumber(0, DIGIT_COUNT - 1);
            break;
        case 3: // Special characters
            result = "!@#$%^&*()_+-=[]{}|;:,.<>?"[randomNumber(0, SPECIAL_CHAR_COUNT - 1)];
            break;
        default:
            result = '\0';
            break;
    }
    return result;
}

// Function to generate a random password
void generatePassword(char *password) {
    int i;

    // First character must be either an uppercase letter or a special character
    password[0] = randomCharacter(1) != '\0' ? randomCharacter(1) : randomCharacter(3);

    for (i = 1; i < PASSWORD_LENGTH; i++) {
        password[i] = randomCharacter(randomNumber(0, 3));
    }

    password[PASSWORD_LENGTH] = '\0';
}

int main() {
    srand(time(NULL));

    char password[PASSWORD_LENGTH + 1];

    generatePassword(password);

    printf("Generated Password: %s\n", password);

    return 0;
}