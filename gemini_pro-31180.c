//GEMINI-pro DATASET v1.0 Category: Secure Password Generator ; Style: Donald Knuth
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORD_LENGTH 128

// Knuth's MIX random number generator
unsigned long mix(unsigned long a, unsigned long b, unsigned long c) {
    a = 69069 * a;
    b = 12345 * b;
    c = 789456 * c;
    return (a ^ b ^ c) % 4294967296;
}

// Generates a random password of a given length
char *generate_password(int length) {
    // Seed the random number generator with the current time
    srand(time(NULL));

    // Allocate memory for the password
    char *password = malloc(length + 1);
    if (password == NULL) {
        return NULL;
    }

    // Generate the password
    for (int i = 0; i < length; i++) {
        // Generate a random number between 33 and 126
        int random_number = rand() % (126 - 33 + 1) + 33;

        // Convert the random number to a character
        char character = (char)random_number;

        // Add the character to the password
        password[i] = character;
    }

    // Terminate the password with a null character
    password[length] = '\0';

    // Return the password
    return password;
}

int main() {
    // Generate a random password of length 10
    char *password = generate_password(10);

    // Print the password
    printf("%s\n", password);

    // Free the memory allocated for the password
    free(password);

    return 0;
}