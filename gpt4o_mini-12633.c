//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 16
#define CHAR_SET_SIZE 94

// Function to create a secure password
void generate_password(char *password) {
    // Define character sets
    const char *lowercase = "abcdefghijklmnopqrstuvwxyz";
    const char *uppercase = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char *digits = "0123456789";
    const char *special_chars = "!@#$%^&*()_+-=[]{}|;':\",.<>?/`~";

    // Combine all character sets together
    const char *all_chars = "abcdefghijklmnopqrstuvwxyz"
                            "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                            "0123456789"
                            "!@#$%^&*()_+-=[]{}|;':\",.<>?/`~";

    // Seed the random number generator
    srand(time(NULL));

    // Ensure the password contains at least one of each character type
    password[0] = lowercase[rand() % strlen(lowercase)];
    password[1] = uppercase[rand() % strlen(uppercase)];
    password[2] = digits[rand() % strlen(digits)];
    password[3] = special_chars[rand() % strlen(special_chars)];

    // Fill the remaining password length with random characters from all sets
    for (int i = 4; i < PASSWORD_LENGTH; i++) {
        password[i] = all_chars[rand() % CHAR_SET_SIZE];
    }

    // Shuffle the password to ensure randomness
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        int j = rand() % PASSWORD_LENGTH;
        // Swap characters
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }

    // Null terminate
    password[PASSWORD_LENGTH] = '\0';
}

// Main function
int main() {
    char password[PASSWORD_LENGTH + 1];  // +1 for null terminator

    printf("Welcome to the Brave Password Generator!\n");
    printf("Generating a secure password for you...\n");

    generate_password(password);
    
    printf("Your secure password is: %s\n", password);
    
    // Additional message for encouragement
    printf("Remember: Always keep your passwords safe and never share them!\n");

    return 0;
}