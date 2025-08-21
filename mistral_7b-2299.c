//MISTRAL-7B DATASET v1.0 Category: Secure Password Generator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Customizable password length
#define PASSWORD_LENGTH 12

// Customizable character set
#define SET_SIZE 62
const char set[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+-=[]{}|\\:;\"'<>,.?/~`";

// Function to generate random number
int rand_int(int limit) {
    static unsigned seed = 1;
    seed = seed * 16807 % 2147483647;
    return (seed / 65536) % limit;
}

// Function to generate random password
void generate_password(char *password) {
    int i, j, index;

    // Initialize password with random character
    password[0] = set[rand_int(SET_SIZE)];

    // Generate remaining characters
    for (i = 1; i < PASSWORD_LENGTH; i++) {
        password[i] = set[rand_int(SET_SIZE)];

        // Make sure last two characters are not the same
        while (password[i - 1] == password[i]) {
            password[i] = set[rand_int(SET_SIZE)];
        }
    }

    // Set last character as newline for better display
    password[PASSWORD_LENGTH] = '\n';
    password[PASSWORD_LENGTH + 1] = '\0';
}

int main() {
    char password[PASSWORD_LENGTH + 2];

    // Seed random number generator with current time
    srand(time(NULL));

    // Generate password and print it to console
    generate_password(password);
    printf("Your new password is:\n%s", password);

    return 0;
}