//Falcon-180B DATASET v1.0 Category: Secure Password Generator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 32
#define MAX_NUM_CHARS 256
#define MIN_NUM_CHARS 8
#define MAX_NUM_NUMBERS 8
#define MAX_NUM_SPECIAL_CHARS 8

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int password_length;
    int num_chars = 0, num_numbers = 0, num_special_chars = 0;
    const char *lowercase_chars = "abcdefghijklmnopqrstuvwxyz";
    const char *uppercase_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char *numbers = "0123456789";
    const char *special_chars = "!@#$%^&*()_+-=[]{}|;:,.<>?/";

    // Initialize random seed
    srand(time(NULL));

    // Determine password length
    password_length = rand() % (MAX_PASSWORD_LENGTH - MIN_NUM_CHARS) + MIN_NUM_CHARS;

    // Generate password characters
    while (num_chars < password_length - MAX_NUM_NUMBERS - MAX_NUM_SPECIAL_CHARS) {
        char rand_char = rand() % 2? lowercase_chars[rand() % strlen(lowercase_chars)] : uppercase_chars[rand() % strlen(uppercase_chars)];
        strcat(password, rand_char);
        num_chars++;
    }

    // Add numbers
    while (num_numbers < MAX_NUM_NUMBERS && num_chars < password_length) {
        char rand_num = numbers[rand() % strlen(numbers)];
        strcat(password, rand_num);
        num_numbers++;
        num_chars++;
    }

    // Add special characters
    while (num_special_chars < MAX_NUM_SPECIAL_CHARS && num_chars < password_length) {
        char rand_spec_char = special_chars[rand() % strlen(special_chars)];
        strcat(password, rand_spec_char);
        num_special_chars++;
        num_chars++;
    }

    // Shuffle password
    for (int i = 0; i < password_length; i++) {
        char rand_index = rand() % password_length;
        char temp = password[i];
        password[i] = password[rand_index];
        password[rand_index] = temp;
    }

    // Print password
    printf("Your secure password is: %s\n", password);

    return 0;
}