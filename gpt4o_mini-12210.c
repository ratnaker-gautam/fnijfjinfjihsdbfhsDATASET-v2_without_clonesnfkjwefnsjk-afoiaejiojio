//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MIN_PASSWORD_LENGTH 12
#define MAX_PASSWORD_LENGTH 20
#define NUM_PASSWORDS 5

const char *UPPERCASE = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char *LOWERCASE = "abcdefghijklmnopqrstuvwxyz";
const char *DIGITS = "0123456789";
const char *SPECIAL_CHARS = "!@#$%^&*()-_=+[]{};:,.<>?";

void generate_password(char *password, int length) {
    int i;
    int char_set_size = strlen(UPPERCASE) + strlen(LOWERCASE) + strlen(DIGITS) + strlen(SPECIAL_CHARS);
    
    // Ensure password contains at least one of each character type
    password[0] = UPPERCASE[rand() % strlen(UPPERCASE)];
    password[1] = LOWERCASE[rand() % strlen(LOWERCASE)];
    password[2] = DIGITS[rand() % strlen(DIGITS)];
    password[3] = SPECIAL_CHARS[rand() % strlen(SPECIAL_CHARS)];
    
    // Fill the rest of the password with random characters
    for (i = 4; i < length; ++i) {
        int random_set = rand() % 4;
        switch (random_set) {
            case 0:
                password[i] = UPPERCASE[rand() % strlen(UPPERCASE)];
                break;
            case 1:
                password[i] = LOWERCASE[rand() % strlen(LOWERCASE)];
                break;
            case 2:
                password[i] = DIGITS[rand() % strlen(DIGITS)];
                break;
            case 3:
                password[i] = SPECIAL_CHARS[rand() % strlen(SPECIAL_CHARS)];
                break;
        }
    }
    
    // Shuffle the generated password to enhance security
    for (i = 0; i < length; ++i) {
        int j = rand() % length;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }

    password[length] = '\0'; // Null-terminate the string
}

void print_passwords(int count, int length) {
    char password[MAX_PASSWORD_LENGTH + 1];
    
    printf("Generated Passwords:\n");
    for (int i = 0; i < count; ++i) {
        generate_password(password, length);
        printf("Password %d: %s\n", i + 1, password);
    }
}

int main() {
    srand(time(NULL)); // Seed pseudo-random number generator
    int password_length = MIN_PASSWORD_LENGTH + rand() % (MAX_PASSWORD_LENGTH - MIN_PASSWORD_LENGTH + 1);

    print_passwords(NUM_PASSWORDS, password_length);

    return 0;
}