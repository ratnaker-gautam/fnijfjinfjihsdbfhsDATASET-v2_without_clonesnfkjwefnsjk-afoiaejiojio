//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12  // Defining the desired password length
#define NUM_CHAR_SETS 4     // Number of character sets

// Function prototypes
void generatePassword(char *password);
void shuffleArray(char *array, int n);
void printPassword(char *password);

// Function to generate a secure password
void generatePassword(char *password) {
    // Characters to choose from
    const char *lowercase = "abcdefghijklmnopqrstuvwxyz";
    const char *uppercase = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char *digits = "0123456789";
    const char *specialChars = "!@#$%^&*()_+[]{}|;:,.<>?";

    // Arrays to hold chosen characters from each set
    password[0] = lowercase[rand() % strlen(lowercase)];   // At least 1 lowercase
    password[1] = uppercase[rand() % strlen(uppercase)];   // At least 1 uppercase
    password[2] = digits[rand() % strlen(digits)];         // At least 1 digit
    password[3] = specialChars[rand() % strlen(specialChars)]; // At least 1 special char

    // Fill the rest of the password length with random characters from all sets
    for (int i = 4; i < PASSWORD_LENGTH; i++) {
        int charSet = rand() % NUM_CHAR_SETS;
        switch (charSet) {
            case 0:
                password[i] = lowercase[rand() % strlen(lowercase)];
                break;
            case 1:
                password[i] = uppercase[rand() % strlen(uppercase)];
                break;
            case 2:
                password[i] = digits[rand() % strlen(digits)];
                break;
            case 3:
                password[i] = specialChars[rand() % strlen(specialChars)];
                break;
        }
    }
    password[PASSWORD_LENGTH] = '\0'; // Null terminate the password string

    // Shuffle the password to ensure randomness
    shuffleArray(password, PASSWORD_LENGTH);
}

// Function to shuffle an array (Fisher-Yates shuffle)
void shuffleArray(char *array, int n) {
    srand(time(0)); // Seed random number generator
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1); // Random index from 0 to i
        char temp = array[i];      // Swap array[i] with the element at random index
        array[i] = array[j];
        array[j] = temp;
    }
}

// Function to print the generated password
void printPassword(char *password) {
    printf("Your generated password is: %s\n", password);
}

int main() {
    // Array to hold the generated password
    char password[PASSWORD_LENGTH + 1]; // +1 for the null terminator

    // Seed the random number generator and generate password
    srand((unsigned int)time(NULL)); // Seed random number generator
    generatePassword(password);

    // Output the password to the user
    printPassword(password);

    return 0;
}