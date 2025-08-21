//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5

// Function prototypes
void generate_password(char *password);
void print_passwords(char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1]);

int main() {
    char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1]; // Array to hold generated passwords

    // Seed the random number generator
    srand((unsigned int)time(NULL));

    // Generate the passwords
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        generate_password(passwords[i]);
    }

    // Print the generated passwords
    print_passwords(passwords);

    return 0;
}

// Function to generate a random password
void generate_password(char *password) {
    // Define character sets to use in password creation
    const char lower[] = "abcdefghijklmnopqrstuvwxyz";
    const char upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char digits[] = "0123456789";
    const char special[] = "!@#$%^&*()-_=+[]{};:,.<>?|";

    // Ensure the password is a null-terminated string
    password[PASSWORD_LENGTH] = '\0';

    // Randomly select one character from each of the four categories
    password[0] = lower[rand() % strlen(lower)];
    password[1] = upper[rand() % strlen(upper)];
    password[2] = digits[rand() % strlen(digits)];
    password[3] = special[rand() % strlen(special)];

    // Fill the rest of the password with random characters from all categories
    const char all[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()-_=+[]{};:,.<>?|";
    
    for (int i = 4; i < PASSWORD_LENGTH; i++) {
        password[i] = all[rand() % strlen(all)];
    }

    // Shuffle the password to make it less predictable
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        int random_index = rand() % PASSWORD_LENGTH;
        char temp = password[i];
        password[i] = password[random_index];
        password[random_index] = temp;
    }
}

// Function to print the generated passwords
void print_passwords(char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1]) {
    printf("Generated Passwords:\n");
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        printf("%d: %s\n", i + 1, passwords[i]);
    }
}