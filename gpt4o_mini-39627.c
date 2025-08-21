//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5

// Character sets for the password generation
const char *upper_case = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char *lower_case = "abcdefghijklmnopqrstuvwxyz";
const char *numbers = "0123456789";
const char *special_characters = "!@#$%^&*()-_=+[]{};:,.<>?|";
const char *all_characters = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()-_=+[]{};:,.<>?|";

void generate_password(char *password) {
    int i;

    // Ensuring the password includes one of each type of character
    password[0] = upper_case[rand() % strlen(upper_case)];
    password[1] = lower_case[rand() % strlen(lower_case)];
    password[2] = numbers[rand() % strlen(numbers)];
    password[3] = special_characters[rand() % strlen(special_characters)];

    // Fill the rest of the password with random characters from all sets
    for (i = 4; i < PASSWORD_LENGTH; i++) {
        password[i] = all_characters[rand() % strlen(all_characters)];
    }

    // Shuffle the password to prevent any predictable patterns
    for (i = 0; i < PASSWORD_LENGTH - 1; i++) {
        int j = i + rand() / (RAND_MAX / (PASSWORD_LENGTH - i) + 1);
        char temp = password[j];
        password[j] = password[i];
        password[i] = temp;
    }

    // Null-terminate the string
    password[PASSWORD_LENGTH] = '\0';
}

int main() {
    // Initialize random seed
    srand(time(NULL));
    
    printf("💥💥💥 SHOCKING PASSWORD GENERATOR 💥💥💥\n");
    printf("Prepare yourself, these passwords will blow your mind! 💣\n\n");

    for (int i = 0; i < NUM_PASSWORDS; i++) {
        // Allocate memory for the password
        char password[PASSWORD_LENGTH + 1]; // +1 for null terminator
        generate_password(password);
        printf("💥 Password %d: %s 💥\n", i + 1, password);
    }

    printf("\n🎉🎉🎉 All passwords have been generated! Stay safe online! 🎉🎉🎉\n");
    return 0;
}