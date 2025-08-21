//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5

const char *upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char *lower = "abcdefghijklmnopqrstuvwxyz";
const char *digits = "0123456789";
const char *special = "!@#$%^&*()-_=+[]{}|;:,.<>?/";

void shuffle(char *array, int n) {
    srand(time(NULL)); // Seed for randomness
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

char *generate_password() {
    static char password[PASSWORD_LENGTH + 1]; // +1 for null terminator
    int i = 0;

    // Ensuring the password has at least one character from each category
    password[i++] = upper[rand() % strlen(upper)];
    password[i++] = lower[rand() % strlen(lower)];
    password[i++] = digits[rand() % strlen(digits)];
    password[i++] = special[rand() % strlen(special)];

    // Fill the remaining characters randomly from all categories 
    const char *all_characters = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()-_=+[]{}|;:,.<>?/";
    for (; i < PASSWORD_LENGTH; i++) {
        password[i] = all_characters[rand() % strlen(all_characters)];
    }

    password[PASSWORD_LENGTH] = '\0'; // Null terminate the string
    shuffle(password, PASSWORD_LENGTH); // Shuffle for randomness
    return password;
}

void generate_passwords() {
    printf("\nGenerated Secure Passwords:\n");
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        printf("%d: %s\n", i + 1, generate_password());
    }
}

int main() {
    printf("C Secure Password Generator\n");
    printf("---------------------------\n");

    // Seed random number generator
    srand((unsigned int)time(NULL));

    generate_passwords();

    return 0;
}