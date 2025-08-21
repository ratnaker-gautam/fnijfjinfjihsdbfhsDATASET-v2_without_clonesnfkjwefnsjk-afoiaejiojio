//Falcon-180B DATASET v1.0 Category: Secure Password Generator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the length of the password
#define PASSWORD_LENGTH 16

// Define the character sets to choose from
char lowercase_chars[] = "abcdefghijklmnopqrstuvwxyz";
char uppercase_chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
char numeric_chars[] = "0123456789";
char special_chars[] = "!@#$%^&*()_+";

// Define the function to generate a random password
void generate_password(char *password, int length) {
    // Initialize the seed for the random number generator
    srand(time(NULL));

    // Loop through each character in the password and choose a random character
    for (int i = 0; i < length; i++) {
        // Choose a random character set
        char *charset;
        if (rand() % 2 == 0) {
            charset = lowercase_chars;
        } else {
            charset = uppercase_chars;
        }

        // Choose a random character from the chosen character set
        int random_index = rand() % strlen(charset);
        password[i] = charset[random_index];
    }

    // Append a random special character to the end of the password
    int special_index = rand() % strlen(special_chars);
    password[length] = special_chars[special_index];
    password[length + 1] = '\0';
}

// Define the main function
int main() {
    // Declare the password variable
    char password[PASSWORD_LENGTH + 1];

    // Generate a random password
    generate_password(password, PASSWORD_LENGTH);

    // Print the generated password
    printf("Your secure password is: %s\n", password);

    return 0;
}