//Falcon-180B DATASET v1.0 Category: Secure Password Generator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12

typedef struct {
    char vowels[5];
    char consonants[21];
} password_generator;

// Function to initialize the password generator
void initialize_generator(password_generator* generator) {
    strcpy(generator->vowels, "aeiouAEIOU");
    strcpy(generator->consonants, "bcdfghjklmnpqrstvwxyzBCDFGHJKLMNPQRSTVWXYZ");
}

// Function to generate a random password
void generate_password(password_generator* generator, char* password) {
    int i, j;

    // Generate a random seed
    srand(time(NULL));

    // Set the first character to a random vowel
    password[0] = generator->vowels[rand() % strlen(generator->vowels)];

    // Fill the rest of the password with random characters
    for (i = 1; i < PASSWORD_LENGTH; i++) {
        do {
            // Generate a random character
            j = rand() % 26;
            if (j < 5) {
                // If the character is a vowel, make sure it's different from the first character
                while (password[0] == generator->vowels[j]) {
                    j = rand() % 5;
                }
            }
            else {
                // If the character is a consonant, make sure it's different from the first character
                while (password[0] == generator->consonants[j - 5]) {
                    j = rand() % 21;
                }
            }

            // Add the character to the password
            password[i] = generator->consonants[j - 5];
        } while (i < PASSWORD_LENGTH - 1 && password[i] == password[i - 1]);
    }

    // Terminate the string
    password[PASSWORD_LENGTH - 1] = '\0';
}

int main() {
    password_generator generator;
    initialize_generator(&generator);
    char password[PASSWORD_LENGTH + 1];

    printf("Enter the number of passwords to generate: ");
    int num_passwords;
    scanf("%d", &num_passwords);

    for (int i = 0; i < num_passwords; i++) {
        generate_password(&generator, password);
        printf("Password %d: %s\n", i + 1, password);
    }

    return 0;
}