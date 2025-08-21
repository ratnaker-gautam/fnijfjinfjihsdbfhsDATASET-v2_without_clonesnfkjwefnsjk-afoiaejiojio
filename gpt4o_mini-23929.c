//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5

const char LOWERCASE[] = "abcdefghijklmnopqrstuvwxyz";
const char UPPERCASE[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char DIGITS[] = "0123456789";
const char SPECIAL[] = "!@#$%^&*()-=_+[]{}|;:,.<>?";
const int LOWERCASE_LEN = sizeof(LOWERCASE) - 1;
const int UPPERCASE_LEN = sizeof(UPPERCASE) - 1;
const int DIGITS_LEN = sizeof(DIGITS) - 1;
const int SPECIAL_LEN = sizeof(SPECIAL) - 1;

void generate_password(char *password) {
    password[0] = LOWERCASE[rand() % LOWERCASE_LEN];
    password[1] = UPPERCASE[rand() % UPPERCASE_LEN];
    password[2] = DIGITS[rand() % DIGITS_LEN];
    password[3] = SPECIAL[rand() % SPECIAL_LEN];

    for (int i = 4; i < PASSWORD_LENGTH; i++) {
        int choice = rand() % 4;
        switch (choice) {
            case 0:
                password[i] = LOWERCASE[rand() % LOWERCASE_LEN];
                break;
            case 1:
                password[i] = UPPERCASE[rand() % UPPERCASE_LEN];
                break;
            case 2:
                password[i] = DIGITS[rand() % DIGITS_LEN];
                break;
            case 3:
                password[i] = SPECIAL[rand() % SPECIAL_LEN];
                break;
        }
    }
    password[PASSWORD_LENGTH] = '\0'; // Null-terminate the password string
}

void shuffle_password(char *password) {
    for (int i = PASSWORD_LENGTH - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }
}

void generate_secure_passwords(int count) {
    char password[PASSWORD_LENGTH + 1];
    for (int i = 0; i < count; i++) {
        generate_password(password);
        shuffle_password(password);
        printf("Generated Password %d: %s\n", i + 1, password);
    }
}

bool is_strong_password(const char *password) {
    bool has_lower = false, has_upper = false, has_digit = false, has_special = false;

    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        if (password[i] >= 'a' && password[i] <= 'z') has_lower = true;
        else if (password[i] >= 'A' && password[i] <= 'Z') has_upper = true;
        else if (password[i] >= '0' && password[i] <= '9') has_digit = true;
        else if (strchr(SPECIAL, password[i])) has_special = true;
    }

    return has_lower && has_upper && has_digit && has_special;
}

int main() {
    srand(time(NULL)); // Seed random number generator with current time
    printf("Secure Password Generator\n");
    printf("===========================\n");
    printf("Generating %d strong passwords:\n", NUM_PASSWORDS);
    generate_secure_passwords(NUM_PASSWORDS);

    return 0;
}