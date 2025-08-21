//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define CHAR_POOL "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()-_=+[]{}|;:,.<>?/"

void generate_password(char *password, size_t length) {
    size_t pool_size = strlen(CHAR_POOL);
    for (size_t i = 0; i < length - 1; i++) {
        password[i] = CHAR_POOL[rand() % pool_size];
    }
    password[length - 1] = '\0'; // Null-terminate the string
}

void display_instructions() {
    printf("~~~~~~ C Secure Password Generator ~~~~~~\n");
    printf("This program will generate a random secure password.\n");
    printf("The password will consist of uppercase, lowercase,\n");
    printf("numbers, and special characters.\n");
    printf("Your generated password will be 12 characters long.\n");
    printf("Press ENTER to generate a new password...\n");
    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
}

void handle_exit() {
    printf("Exiting the Password Generator. Stay secure!\n");
}

int main() {
    char password[PASSWORD_LENGTH];
    int run = 1;

    srand((unsigned int)time(NULL)); // Seed the random number generator

    display_instructions();

    while (run) {
        getchar(); // Wait for user to press ENTER
        generate_password(password, PASSWORD_LENGTH);
        printf("Generated Password: %s\n", password);
        printf("Do you want to generate another password? (y/n): ");
        char response = getchar();
        if (response == 'n' || response == 'N') {
            run = 0;
        } else {
            while (getchar() != '\n'); // Clear the input buffer
        }
    }

    handle_exit();
    return 0;
}