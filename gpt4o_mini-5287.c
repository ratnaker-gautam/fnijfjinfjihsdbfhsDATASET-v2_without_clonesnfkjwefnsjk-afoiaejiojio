//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

/*  ✨✨✨ Welcome to the Secure Password Generator ✨✨✨  */
/*  This program is your digital artisan, forging unique     */
/*  and robust passwords for your security!                */

#define PASSWORD_LENGTH 16      // Length of the generated password
#define NUM_PASSWORDS 5         // Number of passwords to generate

// Function prototypes
void generate_password(char *password);
void display_passwords(char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1]);

int main() {
    // Seed the random number generator
    srand(time(NULL));
    
    char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1]; // Array to hold passwords

    // 🛠️ Crafting secure passwords like a blacksmith! 🛠️
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        generate_password(passwords[i]);
    }

    // 🎨 Showcasing our crafted masterpieces 🎨
    display_passwords(passwords);

    return 0;
}

/* 🌙 Function to generate a secure password 🌙 */
void generate_password(char *password) {
    // Characters to choose from
    const char charset[] = 
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ" // Uppercase
        "abcdefghijklmnopqrstuvwxyz" // Lowercase
        "0123456789"                    // Digits
        "!@#$%^&*()-_=+[]{}|;:,.<>?";   // Special characters

    int charset_size = sizeof(charset) - 1; // Size of charset

    // 🧙‍♂️ Spellbinding the password with randomness! 🧙‍♂️
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        int key = rand() % charset_size; // Random index
        password[i] = charset[key]; // Assign character from charset
    }
    password[PASSWORD_LENGTH] = '\0'; // Null-terminate the string
}

/* 🎉 Function to display the generated passwords 🎉 */
void display_passwords(char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1]) {
    printf("🌟 Generated Secure Passwords 🌟\n");
    printf("--------------------------------\n");
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        printf("Password %02d: %s\n", i + 1, passwords[i]);
    }
    printf("--------------------------------\n");
    printf("✨ Stay safe with your new passwords! ✨\n");
}