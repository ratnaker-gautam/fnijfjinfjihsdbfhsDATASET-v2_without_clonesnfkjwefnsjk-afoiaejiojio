//Falcon2-11B DATASET v1.0 Category: Secure Password Generator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void generate_password(char* password, int length) {
    // Seed the random number generator with current time
    srand(time(NULL));

    // Define characters for each category
    const char* lowercase_chars = "abcdefghijklmnopqrstuvwxyz";
    const char* uppercase_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char* digit_chars = "0123456789";
    const char* special_chars = "!@#$%^&*()-+=[]{};':,.<>?/~`_";

    // Create an array to hold the password characters
    char password_chars[length * 4];

    // Generate characters for each category and store them in the array
    for (int i = 0; i < length * 4; i++) {
        int category = rand() % 4;
        switch (category) {
            case 0:
                strncat(password_chars, lowercase_chars, length);
                break;
            case 1:
                strncat(password_chars, uppercase_chars, length);
                break;
            case 2:
                strncat(password_chars, digit_chars, length);
                break;
            case 3:
                strncat(password_chars, special_chars, length);
                break;
            default:
                // Handle invalid category
                break;
        }
    }

    // Shuffle the characters in the array
    char* shuffled_chars = password_chars;
    while (*shuffled_chars) {
        int random_index = rand() % (strlen(password_chars) - 1);
        char temp = *shuffled_chars;
        *shuffled_chars = *(shuffled_chars + random_index);
        *(shuffled_chars + random_index) = temp;
        shuffled_chars++;
    }

    // Convert the array of characters back to a string
    strcpy(password, shuffled_chars);

    // Free the memory allocated for the password array
    free(password_chars);
}

int main() {
    int length = 16; // Set the desired password length

    char password[length + 1]; // Allocate memory for the password string

    generate_password(password, length);

    // Print the generated password
    printf("Generated password: %s\n", password);

    // Free the memory allocated for the password string
    free(password);

    return 0;
}