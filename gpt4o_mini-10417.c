//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 16
#define NUM_PASSWORDS 5

const char *upper_case = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char *lower_case = "abcdefghijklmnopqrstuvwxyz";
const char *digits = "0123456789";
const char *special_chars = "!@#$%^&*()-_=+[]{};:,.<>?";

void seed_random() {
    srand(time(NULL));
}

char get_random_char(const char *charset) {
    return charset[rand() % strlen(charset)];
}

void generate_password(char *password) {
    // Ensure the password meets criteria:
    // At least one upper, one lower, one digit, and one special char
    password[0] = get_random_char(upper_case);
    password[1] = get_random_char(lower_case);
    password[2] = get_random_char(digits);
    password[3] = get_random_char(special_chars);

    for (int i = 4; i < PASSWORD_LENGTH; i++) {
        const char *all_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()-_=+[]{};:,.<>?";
        password[i] = get_random_char(all_chars);
    }

    // Shuffle the password to make it more random
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        int j = rand() % PASSWORD_LENGTH;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }

    // Null terminate the password string
    password[PASSWORD_LENGTH] = '\0';
}

void print_passwords(int num_passwords) {
    char password[PASSWORD_LENGTH + 1]; // +1 for the null terminator
    for (int i = 0; i < num_passwords; i++) {
        generate_password(password);
        printf("Secure Password %d: %s\n", i + 1, password);
    }
}

int main() {
    printf("Welcome to the Secure Password Generator!\n");
    printf("We will generate %d secure passwords for you.\n", NUM_PASSWORDS);
    
    // Seed the random number generator.
    seed_random();

    // Generate and print passwords.
    print_passwords(NUM_PASSWORDS);
    
    printf("\nStay secure! Remember to change your passwords regularly.\n");
    return 0;
}