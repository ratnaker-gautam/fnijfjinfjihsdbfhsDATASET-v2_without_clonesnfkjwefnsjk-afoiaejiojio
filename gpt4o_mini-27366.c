//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define SYMBOLS "!@#$%^&*()-_=+[]{}|;:,.<>?/`~"
#define NUMBERS "0123456789"
#define LOWERCASE "abcdefghijklmnopqrstuvwxyz"
#define UPPERCASE "ABCDEFGHIJKLMNOPQRSTUVWXYZ"

// Function to generate a secure password
void generate_password(char *password) {
    int i;
    
    // Add at least one character from each category for security
    password[0] = LOWERCASE[rand() % strlen(LOWERCASE)];
    password[1] = UPPERCASE[rand() % strlen(UPPERCASE)];
    password[2] = NUMBERS[rand() % strlen(NUMBERS)];
    password[3] = SYMBOLS[rand() % strlen(SYMBOLS)];
    
    // Fill the rest of the password with random characters from all categories
    for (i = 4; i < PASSWORD_LENGTH; i++) {
        int category = rand() % 4;
        switch (category) {
            case 0:
                password[i] = LOWERCASE[rand() % strlen(LOWERCASE)];
                break;
            case 1:
                password[i] = UPPERCASE[rand() % strlen(UPPERCASE)];
                break;
            case 2:
                password[i] = NUMBERS[rand() % strlen(NUMBERS)];
                break;
            case 3:
                password[i] = SYMBOLS[rand() % strlen(SYMBOLS)];
                break;
        }
    }
    
    // Shuffle the password to ensure randomness
    for (i = 0; i < PASSWORD_LENGTH - 1; i++) {
        int j = rand() % (PASSWORD_LENGTH - i) + i;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }
    
    // Null terminate the string
    password[PASSWORD_LENGTH] = '\0';
}

// Function to print the password in a Cyberpunk style
void print_password(const char *password) {
    printf("\n===============================\n");
    printf("  Your Cyberpunk Password: \n");
    printf("  $> %s\n", password);
    printf("  Hack the system, own the night!\n");
    printf("===============================\n");
}

// Main function
int main() {
    char password[PASSWORD_LENGTH + 1]; // +1 for null terminator
    srand((unsigned int)time(NULL)); // Seed the random number generator

    printf("Initializing Cyberpunk Password Generator...\n");
    printf("Loading...\n");
    // Simulating a loader animation
    for (int delay = 0; delay < 3; delay++) {
        printf(". ");
        fflush(stdout);
        sleep(1);
    }
    
    // Generate the secure password
    generate_password(password);
    
    // Print the created password
    print_password(password);
    
    return 0;
}