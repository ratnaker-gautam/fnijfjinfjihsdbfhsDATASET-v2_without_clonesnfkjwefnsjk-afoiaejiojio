//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_LENGTH 12
#define ASCII_UPPER_START 65
#define ASCII_UPPER_END 90
#define ASCII_LOWER_START 97
#define ASCII_LOWER_END 122
#define ASCII_DIGIT_START 48
#define ASCII_DIGIT_END 57
#define ASCII_SPECIAL_START 33
#define ASCII_SPECIAL_END 47

// Function to generate a random character based on the specified type
char random_char(char type) {
    switch (type) {
        case 'U': // Uppercase
            return (char)(rand() % (ASCII_UPPER_END - ASCII_UPPER_START + 1) + ASCII_UPPER_START);
        case 'L': // Lowercase
            return (char)(rand() % (ASCII_LOWER_END - ASCII_LOWER_START + 1) + ASCII_LOWER_START);
        case 'D': // Digit
            return (char)(rand() % (ASCII_DIGIT_END - ASCII_DIGIT_START + 1) + ASCII_DIGIT_START);
        case 'S': // Special
            return (char)(rand() % (ASCII_SPECIAL_END - ASCII_SPECIAL_START + 1) + ASCII_SPECIAL_START);
        default:
            return 0;
    }
}

// Function to generate a secure password
void generate_password(char *password, int length) {
    char types[] = {'U', 'L', 'D', 'S'};

    // Ensure the password has at least one of each character type
    password[0] = random_char('U');
    password[1] = random_char('L');
    password[2] = random_char('D');
    password[3] = random_char('S');

    // Fill the rest of the password with random characters
    for (int i = 4; i < length; i++) {
        password[i] = random_char(types[rand() % 4]);
    }

    // Shuffle the password to avoid predictable positions
    for (int i = length - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }

    password[length] = '\0'; // Null terminate the string
}

// Function to check if the password meets strength requirements
int check_password_strength(const char *password) {
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    for (int i = 0; password[i] != '\0'; i++) {
        if (password[i] >= ASCII_UPPER_START && password[i] <= ASCII_UPPER_END) {
            has_upper = 1;
        } else if (password[i] >= ASCII_LOWER_START && password[i] <= ASCII_LOWER_END) {
            has_lower = 1;
        } else if (password[i] >= ASCII_DIGIT_START && password[i] <= ASCII_DIGIT_END) {
            has_digit = 1;
        } else if (password[i] >= ASCII_SPECIAL_START && password[i] <= ASCII_SPECIAL_END) {
            has_special = 1;
        }
    }

    return has_upper && has_lower && has_digit && has_special;
}

int main() {
    srand(time(NULL));  // Seed the random number generator

    char password[PASSWORD_LENGTH + 1];  // +1 for the null terminator

    // Generate and display secure passwords
    for (int i = 0; i < 5; i++) {
        generate_password(password, PASSWORD_LENGTH);
        printf("Generated Password: %s\n", password);

        if (check_password_strength(password)) {
            printf("Password meets complexity requirements.\n");
        } else {
            printf("Password does not meet complexity requirements.\n");
        }
        printf("\n");
    }

    return 0;
}