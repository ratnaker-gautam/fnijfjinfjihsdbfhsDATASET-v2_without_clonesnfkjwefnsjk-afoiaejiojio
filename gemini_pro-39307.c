//GEMINI-pro DATASET v1.0 Category: Secure Password Generator ; Style: genius
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Define the character sets */
#define CHARSET_UPPERCASE "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define CHARSET_LOWERCASE "abcdefghijklmnopqrstuvwxyz"
#define CHARSET_DIGITS "0123456789"
#define CHARSET_SYMBOLS "~!@#$%^&*()_+"

/* Define the password length */
#define PASSWORD_LENGTH 16

/* Define the function to generate a random character from a given character set */
char generate_random_character(const char *charset) {
    int index = rand() % strlen(charset);
    return charset[index];
}

/* Define the function to shuffle a given array of characters */
void shuffle_characters(char *array, int length) {
    for (int i = 0; i < length - 1; i++) {
        int j = rand() % (length - i);
        char temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

/* Define the function to generate a random password */
char *generate_random_password() {
    char password[PASSWORD_LENGTH + 1];

    /* Create an array of all the characters in the character sets */
    char charset[] = CHARSET_UPPERCASE CHARSET_LOWERCASE CHARSET_DIGITS CHARSET_SYMBOLS;

    /* Generate a random character from each character set */
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        int charset_index = rand() % (strlen(charset) / 4);
        password[i] = generate_random_character(charset + (charset_index * strlen(charset) / 4));
    }

    /* Shuffle the characters in the password */
    shuffle_characters(password, PASSWORD_LENGTH);

    /* Terminate the password string */
    password[PASSWORD_LENGTH] = '\0';

    /* Return the password */
    return strdup(password);
}

int main() {
    /* Initialize the random seed */
    srand(time(NULL));

    /* Generate a random password */
    char *password = generate_random_password();

    /* Print the password */
    printf("Generated password: %s\n", password);

    /* Free the memory allocated for the password */
    free(password);

    return 0;
}