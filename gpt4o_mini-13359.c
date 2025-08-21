//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12 // Length of the generated password
#define NUM_SYMBOLS 10
#define NUM_UPPERCASE 26
#define NUM_LOWERCASE 26
#define NUM_NUMBERS 10

// Function prototypes
void generate_password(char *password);
void shuffle_string(char *string);

int main() {
    // Seed the random number generator for true randomness!
    srand((unsigned int)time(NULL));

    const int num_passwords = 5; // Change this for more passwords!
    char password[PASSWORD_LENGTH + 1]; // +1 for the null terminator

    printf("Welcome to the Energetic Secure Password Generator!\n\n");

    for (int i = 0; i < num_passwords; i++) {
        printf("Generating password %d...\n", i + 1);
        generate_password(password);
        printf("Your secure password is: %s\n\n", password);
    }

    printf("Stay secure! Protect your data like a superhero!\n");
    return 0;
}

// Function to generate a secure password
void generate_password(char *password) {
    const char lowercase[] = "abcdefghijklmnopqrstuvwxyz";
    const char uppercase[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char numbers[] = "0123456789";
    const char symbols[] = "!@#$%^&*()-_=+[]{}|;:,.<>?";

    // Ensure the password contains at least one character from each category
    password[0] = lowercase[rand() % NUM_LOWERCASE];
    password[1] = uppercase[rand() % NUM_UPPERCASE];
    password[2] = numbers[rand() % NUM_NUMBERS];
    password[3] = symbols[rand() % NUM_SYMBOLS];

    // Fill the rest of the password
    for (int i = 4; i < PASSWORD_LENGTH; i++) {
        int category = rand() % 4; // Randomly choose between categories
        switch (category) {
            case 0: // Lowercase
                password[i] = lowercase[rand() % NUM_LOWERCASE];
                break;
            case 1: // Uppercase
                password[i] = uppercase[rand() % NUM_UPPERCASE];
                break;
            case 2: // Numbers
                password[i] = numbers[rand() % NUM_NUMBERS];
                break;
            case 3: // Symbols
                password[i] = symbols[rand() % NUM_SYMBOLS];
                break;
        }
    }
    
    password[PASSWORD_LENGTH] = '\0'; // Null-terminate the string
    shuffle_string(password); // Shuffle for extra security
}

// Function to shuffle a string to make the password less predictable
void shuffle_string(char *string) {
    int n = strlen(string);
    for (int i = 0; i < n - 1; i++) {
        int j = i + rand() / (RAND_MAX / (n - i) + 1);
        // Swap characters
        char temp = string[j];
        string[j] = string[i];
        string[i] = temp;
    }
}