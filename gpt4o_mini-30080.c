//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12   // Length of the generated password
#define NUM_PASSWORDS 10     // Number of passwords to generate

// Function to generate a random password
void generate_password(char *password) {
    const char *upper_case = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char *lower_case = "abcdefghijklmnopqrstuvwxyz";
    const char *digits = "0123456789";
    const char *special_chars = "!@#$%^&*()-_=+[]{};:,.<>?";

    // Combine all characters into one string
    const char *all_characters = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()-_=+[]{};:,.<>?";
    int all_characters_length = strlen(all_characters);

    // Ensure that each password contains at least one of each character type
    password[0] = upper_case[rand() % strlen(upper_case)];
    password[1] = lower_case[rand() % strlen(lower_case)];
    password[2] = digits[rand() % strlen(digits)];
    password[3] = special_chars[rand() % strlen(special_chars)];

    // Fill the remaining characters randomly
    for (int i = 4; i < PASSWORD_LENGTH; i++) {
        password[i] = all_characters[rand() % all_characters_length];
    }

    // Shuffle the password to ensure random order of characters
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        int j = rand() % PASSWORD_LENGTH;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }

    // Null-terminate the password string
    password[PASSWORD_LENGTH] = '\0';
}

// Function to display a cheerful introduction
void cheerful_intro() {
    printf("🎉 Welcome to the Joyful Password Generator! 🎉\n");
    printf("Let us sprinkle some security magic on your passwords!\n\n");
}

// Function to display a cheerful goodbye
void cheerful_goodbye() {
    printf("\n🌟 Thanks for using the Joyful Password Generator! 🌟\n");
    printf("Stay safe, stay secure, and have a wonderful day! 😊\n");
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    cheerful_intro();

    // Generate and display passwords
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        char password[PASSWORD_LENGTH + 1]; // +1 for null-terminator
        generate_password(password);
        printf("✨ Password %d: %s\n", i + 1, password);
    }

    cheerful_goodbye();

    return 0;
}