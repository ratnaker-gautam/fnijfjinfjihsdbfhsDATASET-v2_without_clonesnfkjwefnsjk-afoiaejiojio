//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 16   // Length of the password to be generated
#define CHARSET_SIZE 4       // Number of character types to choose from
#define UPPERCASE_START 'A'
#define UPPERCASE_END 'Z'
#define LOWERCASE_START 'a'
#define LOWERCASE_END 'z'
#define DIGIT_START '0'
#define DIGIT_END '9'
#define SPECIAL_CHARACTERS "!@#$%^&*()-_=+[]{};:,.<>?/"

void generate_password(char *password, size_t length) {
    const char *uppercase = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char *lowercase = "abcdefghijklmnopqrstuvwxyz";
    const char *digits = "0123456789";
    const char *special_chars = SPECIAL_CHARACTERS;

    // Seed the random number generator
    srand(time(NULL));

    for (size_t i = 0; i < length; i++) {
        int random_choice = rand() % CHARSET_SIZE;

        switch (random_choice) {
            case 0:
                password[i] = uppercase[rand() % strlen(uppercase)];
                break;
            case 1:
                password[i] = lowercase[rand() % strlen(lowercase)];
                break;
            case 2:
                password[i] = digits[rand() % strlen(digits)];
                break;
            case 3:
                password[i] = special_chars[rand() % strlen(special_chars)];
                break;
        }
    }
    
    password[length] = '\0'; // Null-terminate the string
}

int main() {
    char password[PASSWORD_LENGTH + 1]; // +1 for null terminator

    printf("Generating a secure password...\n");
    generate_password(password, PASSWORD_LENGTH);
    
    printf("Your secure password is: %s\n", password);

    return 0;
}