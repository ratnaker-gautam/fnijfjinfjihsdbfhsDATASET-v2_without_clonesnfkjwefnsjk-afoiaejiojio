//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5

// Function to generate a random character from the provided set
char getRandomCharacter(const char* characters) {
    int index = rand() % strlen(characters);
    return characters[index];
}

// Function to generate a secure password
void generateSecurePassword(char* password) {
    const char uppercase[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char lowercase[] = "abcdefghijklmnopqrstuvwxyz";
    const char digits[] = "0123456789";
    const char special[] = "!@#$%^&*()-_=+";
    
    // Ensure password has at least one uppercase, one lowercase, one digit, and one special character
    password[0] = getRandomCharacter(uppercase);
    password[1] = getRandomCharacter(lowercase);
    password[2] = getRandomCharacter(digits);
    password[3] = getRandomCharacter(special);
    
    // Fill in the rest of the password with random characters
    const char allCharacters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()-_=+";
    for (int i = 4; i < PASSWORD_LENGTH; i++) {
        password[i] = getRandomCharacter(allCharacters);
    }
    
    // Shuffle the password to randomize the order of the characters
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        int randIndex = rand() % PASSWORD_LENGTH;
        char temp = password[i];
        password[i] = password[randIndex];
        password[randIndex] = temp;
    }
    
    password[PASSWORD_LENGTH] = '\0'; // Null terminate the string
}

// Function to generate multiple secure passwords
void generateMultiplePasswords(int numPasswords) {
    char password[PASSWORD_LENGTH + 1]; // +1 for null terminator

    printf("Generated Secure Passwords:\n");
    for (int i = 0; i < numPasswords; i++) {
        generateSecurePassword(password);
        printf("%d: %s\n", i + 1, password);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    printf("Welcome to the Secure Password Generator!\n");
    generateMultiplePasswords(NUM_PASSWORDS);
    
    return 0;
}