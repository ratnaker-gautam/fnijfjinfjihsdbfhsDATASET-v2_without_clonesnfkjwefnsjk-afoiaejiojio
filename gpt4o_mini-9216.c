//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASS_LENGTH 16
#define NUM_PASSWORDS 5

const char *upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char *lower = "abcdefghijklmnopqrstuvwxyz";
const char *digits = "0123456789";
const char *special = "!@#$%^&*()-_=+[]{}|;:,.<>?";

void generate_password(char *password) {
    int i;
    int upper_pos, lower_pos, digit_pos, special_pos;

    // Ensure password contains at least one of each character set
    password[0] = upper[rand() % strlen(upper)];
    password[1] = lower[rand() % strlen(lower)];
    password[2] = digits[rand() % strlen(digits)];
    password[3] = special[rand() % strlen(special)];

    // Fill the rest of the password with random characters from all sets
    for (i = 4; i < PASS_LENGTH; i++) {
        int rand_set = rand() % 4; // Randomly choose from 4 sets

        switch(rand_set) {
            case 0:
                password[i] = upper[rand() % strlen(upper)];
                break;
            case 1:
                password[i] = lower[rand() % strlen(lower)];
                break;
            case 2:
                password[i] = digits[rand() % strlen(digits)];
                break;
            case 3:
                password[i] = special[rand() % strlen(special)];
                break;
        }
    }

    // Shuffle the password to eliminate any predictable sequence
    for (i = 0; i < PASS_LENGTH; i++) {
        int j = rand() % PASS_LENGTH;
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }

    password[PASS_LENGTH] = '\0'; // Null-terminate the password
}

void print_passwords(int num_passwords) {
    char password[PASS_LENGTH + 1];
    for (int i = 0; i < num_passwords; i++) {
        generate_password(password);
        printf("Password %d: %s\n", i + 1, password);
    }
}

int main() {
    srand((unsigned int)time(NULL)); // Seed the random number generator

    printf("Secure Password Generator\n");
    printf("===========================\n");
    print_passwords(NUM_PASSWORDS);

    return 0;
}