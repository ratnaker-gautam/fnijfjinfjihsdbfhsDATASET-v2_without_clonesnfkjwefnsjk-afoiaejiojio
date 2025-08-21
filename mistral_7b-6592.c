//MISTRAL-7B DATASET v1.0 Category: Secure Password Generator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define PASSWORD_LENGTH 12
#define MIN_LOWER 97
#define MAX_LOWER 122
#define MIN_UPPER 65
#define MAX_UPPER 90
#define MIN_DIGIT 48
#define MAX_DIGIT 57
#define MIN_SPECIAL 33
#define MAX_SPECIAL 126
// Function to generate random number
int randomNumber(int min, int max) {
    return rand() % (max - min + 1) + min;
}
// Function to generate random character from given range
char randomCharacter(int charType) {
    switch (charType) {
        case 1:
            return randomNumber(MIN_LOWER, MAX_LOWER) + 'a';
        case 2:
            return randomNumber(MIN_UPPER, MAX_UPPER) + 'A';
        case 3:
            return randomNumber(MIN_DIGIT, MAX_DIGIT) + '0';
        case 4:
            return randomNumber(MIN_SPECIAL, MAX_SPECIAL);
        default:
            return '\0';
    }
}
// Function to generate a random password
void generatePassword(char *password) {
    int length = PASSWORD_LENGTH;
    int randomType;
    int i;

    // Seed the random number generator
    srand(time(NULL));

    // Generate password by adding random characters of different types
    for (i = 0; i < length; i++) {
        randomType = randomNumber(0, 3);
        password[i] = randomCharacter(randomType);
    }

    // Add null terminator at the end
    password[length] = '\0';
}
// Function to print the generated password
void printPassword(char *password) {
    printf("Generated Password: %s\n", password);
}
int main() {
    char password[PASSWORD_LENGTH + 1];

    // Generate and print the random password
    generatePassword(password);
    printPassword(password);

    return 0;
}