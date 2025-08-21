//Falcon-180B DATASET v1.0 Category: Secure Password Generator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define LOWERCASE_LETTERS "abcdefghijklmnopqrstuvwxyz"
#define UPPERCASE_LETTERS "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define NUMBERS "0123456789"
#define SPECIAL_CHARACTERS "!@#$%^&*()_+-=[]{}|;':\",./<>?"

// Function to generate a random character from a given string
char get_random_character(char* characters) {
    int random_index = rand() % strlen(characters);
    return characters[random_index];
}

// Function to generate a random password with the given length
char* generate_password(int length) {
    char* password = malloc(length + 1);
    if (password == NULL) {
        printf("Error: Unable to allocate memory.\n");
        exit(1);
    }

    // Initialize the password with random characters
    for (int i = 0; i < length; i++) {
        password[i] = get_random_character(LOWERCASE_LETTERS "0123456789");
    }

    // Replace some characters with uppercase letters and special characters
    int num_special_chars = rand() % 3 + 2;
    int num_uppercase_chars = rand() % 3 + 2;
    for (int i = 0; i < num_special_chars; i++) {
        int random_index = rand() % strlen(SPECIAL_CHARACTERS);
        password[rand() % length] = SPECIAL_CHARACTERS[random_index];
    }
    for (int i = 0; i < num_uppercase_chars; i++) {
        int random_index = rand() % strlen(UPPERCASE_LETTERS);
        password[rand() % length] = UPPERCASE_LETTERS[random_index];
    }

    // Shuffle the characters in the password
    for (int i = 0; i < length; i++) {
        int random_index = rand() % length;
        char temp = password[i];
        password[i] = password[random_index];
        password[random_index] = temp;
    }

    password[length] = '\0';
    return password;
}

int main() {
    int password_length = 12;
    char* password = generate_password(password_length);

    printf("Generated password: %s\n", password);

    free(password);
    return 0;
}