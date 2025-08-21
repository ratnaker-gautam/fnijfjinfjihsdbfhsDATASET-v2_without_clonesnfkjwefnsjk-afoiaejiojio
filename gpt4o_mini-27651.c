//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5

const char *upper_case = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char *lower_case = "abcdefghijklmnopqrstuvwxyz";
const char *digits = "0123456789";
const char *special_chars = "!@#$%^&*()-_=+[]{}|;:,.<>?";

void generate_password(char *password) {
    int i;

    // Ensure at least one character from each category
    password[0] = upper_case[rand() % strlen(upper_case)];
    password[1] = lower_case[rand() % strlen(lower_case)];
    password[2] = digits[rand() % strlen(digits)];
    password[3] = special_chars[rand() % strlen(special_chars)];

    // Fill the rest of the password with random characters from all categories
    const char *all_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()-_=+[]{}|;:,.<>?";
    for (i = 4; i < PASSWORD_LENGTH; i++) {
        password[i] = all_chars[rand() % strlen(all_chars)];
    }

    // Shuffle the password to avoid predictable positions
    for (i = 0; i < PASSWORD_LENGTH; i++) {
        int j = rand() % PASSWORD_LENGTH;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }
    
    password[PASSWORD_LENGTH] = '\0'; // Null-terminate the string
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1]; // To hold the generated passwords
    int i;

    printf("🎉 Welcome to the Secure Password Generator! 🎉\n");
    printf("Let's create some ultra-secure passwords for you!\n\n");

    for (i = 0; i < NUM_PASSWORDS; i++) {
        generate_password(passwords[i]);
        printf("Password %d: %s\n", i + 1, passwords[i]);
    }

    printf("\n✨ All done! Remember to save your passwords securely! ✨\n");

    return 0;
}