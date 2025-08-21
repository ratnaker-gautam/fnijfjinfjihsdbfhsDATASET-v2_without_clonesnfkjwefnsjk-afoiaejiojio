//Falcon-180B DATASET v1.0 Category: Secure Password Generator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define PASSWORD_LENGTH 12 // Length of the password
#define NUM_CHARS 62 // Number of possible characters
#define UPPER_BOUND 25 // Upper bound of the seed

// Function to generate a random password
void generatePassword(char *password) {
    int i = 0;
    int charCount = 0;
    char ch;

    // Seed the random number generator with the current time
    srand(time(NULL));

    // Loop until the password is the desired length
    while (charCount < PASSWORD_LENGTH) {
        // Generate a random number between 0 and NUM_CHARS - 1
        int randNum = rand() % NUM_CHARS;

        // Check if the character is a letter or number
        if (randNum >= 0 && randNum <= 9) {
            password[i] = randNum + '0';
        } else if (randNum >= 10 && randNum <= 25) {
            password[i] = randNum + 'A' - 10;
        } else {
            password[i] = randNum + 'a' - 26;
        }

        // Increment the character count
        charCount++;

        // Move to the next character
        i++;
    }

    // Terminate the string
    password[i] = '\0';
}

int main() {
    char password[PASSWORD_LENGTH + 1];

    // Generate a new password
    generatePassword(password);

    // Print the password
    printf("Your new password is: %s\n", password);

    return 0;
}