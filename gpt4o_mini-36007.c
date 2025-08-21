//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5

const char lower_case[] = "abcdefghijklmnopqrstuvwxyz";
const char upper_case[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char digits[] = "0123456789";
const char special_characters[] = "!@#$%^&*()-_=+[]{};:,.<>?/";

void generate_password(char *password) {
    int i;
    // Ensure at least one character from each category
    password[0] = lower_case[rand() % (sizeof(lower_case) - 1)];
    password[1] = upper_case[rand() % (sizeof(upper_case) - 1)];
    password[2] = digits[rand() % (sizeof(digits) - 1)];
    password[3] = special_characters[rand() % (sizeof(special_characters) - 1)];

    // Fill the rest of the password with random characters from all categories
    const char all_characters[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()-_=+[]{};:,.<>?/";
    for (i = 4; i < PASSWORD_LENGTH; i++) {
        password[i] = all_characters[rand() % (sizeof(all_characters) - 1)];
    }

    // Shuffle the password
    for (i = 0; i < PASSWORD_LENGTH; i++) {
        int r = rand() % PASSWORD_LENGTH;
        char temp = password[i];
        password[i] = password[r];
        password[r] = temp;
    }

    // Null-terminate the password
    password[PASSWORD_LENGTH] = '\0';
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1];

    printf("Secure Password Generator\n");
    printf("==========================\n");

    for (int i = 0; i < NUM_PASSWORDS; i++) {
        generate_password(passwords[i]);
        printf("Password %d: %s\n", i + 1, passwords[i]);
    }

    return 0;
}