//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Function to generate a random number between min and max
int random_number(int min, int max) {
    return min + rand() % (max - min + 1);
}

// Function to generate a secure password
void generate_password(char *password, int length) {
    const char *lowercase = "abcdefghijklmnopqrstuvwxyz";
    const char *uppercase = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char *digits = "0123456789";
    const char *special_chars = "!@#$%^&*()-_=+[]{};:,.<>?";
    
    const char *all_chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()-_=+[]{};:,.<>?";

    // Ensure password has at least one character from each category
    password[0] = lowercase[random_number(0, strlen(lowercase) - 1)];
    password[1] = uppercase[random_number(0, strlen(uppercase) - 1)];
    password[2] = digits[random_number(0, strlen(digits) - 1)];
    password[3] = special_chars[random_number(0, strlen(special_chars) - 1)];

    // Fill the rest of the password with random characters
    for (int i = 4; i < length; i++) {
        password[i] = all_chars[random_number(0, strlen(all_chars) - 1)];
    }

    // Shuffle the password to distribute the characters randomly
    for (int i = 0; i < length; i++) {
        int j = random_number(0, length - 1);
        char temp = password[i];
        password[i] = password[j];
        password[j] = temp;
    }

    // Null terminate the password string
    password[length] = '\0';
}

// Main function
int main() {
    int length = 12;  // Default password length
    char password[100]; // Buffer to hold the generated password

    // Seed the random number generator
    srand(time(NULL));

    printf("Welcome to the Secure Password Generator!\n");
    printf("Enter desired password length (min 8, max 100). Default is 12: ");
    
    char input[10];
    fgets(input, sizeof(input), stdin);
    
    // Check if user has entered a valid number
    int user_length = atoi(input);
    if (user_length >= 8 && user_length <= 100) {
        length = user_length;
    } else {
        printf("Using default length of %d.\n", length);
    }

    // Generate the password
    generate_password(password, length);

    // Display the generated password
    printf("Your secure password is: %s\n", password);
    
    return 0;
}