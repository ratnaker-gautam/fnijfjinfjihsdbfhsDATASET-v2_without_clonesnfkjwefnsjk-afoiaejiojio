//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5

void generatePassword(char *password) {
    // Chosen characters for the password
    const char *lower = "abcdefghijklmnopqrstuvwxyz";
    const char *upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char *digits = "0123456789";
    const char *special = "!@#$%^&*()-_=+[]{}|;:,.<>?";

    // Create a character set that includes all types
    char charset[100];
    strcpy(charset, lower);
    strcat(charset, upper);
    strcat(charset, digits);
    strcat(charset, special);
    
    // Ensure the password contains at least one of each type
    password[0] = lower[rand() % strlen(lower)]; // at least one lowercase
    password[1] = upper[rand() % strlen(upper)]; // at least one uppercase
    password[2] = digits[rand() % strlen(digits)]; // at least one digit
    password[3] = special[rand() % strlen(special)]; // at least one special character

    // Fill the rest of the password
    for (int i = 4; i < PASSWORD_LENGTH; i++) {
        password[i] = charset[rand() % strlen(charset)];
    }

    // Shuffle the password to ensure randomness
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        int j = rand() % PASSWORD_LENGTH;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }
    
    // Null terminate the password string
    password[PASSWORD_LENGTH] = '\0';
}

void printPasswords(int num) {
    for (int i = 0; i < num; i++) {
        char password[PASSWORD_LENGTH + 1];
        generatePassword(password);
        printf("Password %d: %s\n", i + 1, password);
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));
    
    printf("Welcome to the Donald Knuth Style Secure Password Generator!\n\n");
    printf("Generating %d unique passwords of length %d...\n\n", NUM_PASSWORDS, PASSWORD_LENGTH);
    
    // Produce the passwords
    printPasswords(NUM_PASSWORDS);
    
    printf("\nKeep your passwords secure!\n");
    
    return 0;
}