//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5
#define MIN_UPPERCASE 2
#define MIN_LOWERCASE 2
#define MIN_NUMBERS 2
#define MIN_SPECIAL 2

const char uppercase_chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char lowercase_chars[] = "abcdefghijklmnopqrstuvwxyz";
const char number_chars[] = "0123456789";
const char special_chars[] = "!@#$%^&*()_+-=[]{}|;:'\",.<>?/`~";

void generate_password(char *password) {
    int i, count_upper = 0, count_lower = 0, count_number = 0, count_special = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Generating required characters
    for (i = 0; i < PASSWORD_LENGTH; i++) {
        int choice = rand() % 4; // Randomly choose one of the character sets

        if (choice == 0 && count_upper < MIN_UPPERCASE) {
            password[i] = uppercase_chars[rand() % strlen(uppercase_chars)];
            count_upper++;
        }
        else if (choice == 1 && count_lower < MIN_LOWERCASE) {
            password[i] = lowercase_chars[rand() % strlen(lowercase_chars)];
            count_lower++;
        }
        else if (choice == 2 && count_number < MIN_NUMBERS) {
            password[i] = number_chars[rand() % strlen(number_chars)];
            count_number++;
        }
        else if (choice == 3 && count_special < MIN_SPECIAL) {
            password[i] = special_chars[rand() % strlen(special_chars)];
            count_special++;
        }
        else { // If the chosen category limit is reached, pick from any available category
            char *available_chars;
            if (count_upper < MIN_UPPERCASE)
                available_chars = uppercase_chars;
            else if (count_lower < MIN_LOWERCASE)
                available_chars = lowercase_chars;
            else if (count_number < MIN_NUMBERS)
                available_chars = number_chars;
            else if (count_special < MIN_SPECIAL)
                available_chars = special_chars;
            else
                available_chars = uppercase_chars; // Fallback

            password[i] = available_chars[rand() % strlen(available_chars)];
        }
    }
    
    // Shuffle the password to ensure randomness
    for (i = 0; i < PASSWORD_LENGTH; i++) {
        int rand_index = rand() % PASSWORD_LENGTH;
        char temp = password[i];
        password[i] = password[rand_index];
        password[rand_index] = temp;
    }

    password[PASSWORD_LENGTH] = '\0'; // Null-terminate the string
}

void generate_passwords(int num_passwords) {
    char password[PASSWORD_LENGTH + 1]; // +1 for the null terminator
    printf("Generated Passwords:\n");
    for (int i = 0; i < num_passwords; i++) {
        generate_password(password);
        printf("%s\n", password);
    }
}

int main() {
    printf("C Secure Password Generator\n");
    printf("===========================\n");

    generate_passwords(NUM_PASSWORDS);

    return 0;
}