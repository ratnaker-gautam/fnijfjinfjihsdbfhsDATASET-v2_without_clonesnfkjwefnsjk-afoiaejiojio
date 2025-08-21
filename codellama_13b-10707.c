//Code Llama-13B DATASET v1.0 Category: Password management ; Style: scientific
/*
 * Program: Password Management
 * Author: John Doe
 * Date: 2023-02-28
 * Purpose: To demonstrate a unique C Password management example program in a scientific style.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PASSWORD_LENGTH 12

// Function to generate a random password
void generate_password(char *password) {
    // Initialize the password with a random character
    password[0] = 'a' + rand() % 26;
    // Add the remaining characters randomly
    for (int i = 1; i < MAX_PASSWORD_LENGTH; i++) {
        password[i] = 'a' + rand() % 26;
    }
    // Add a null terminator to the end of the password
    password[MAX_PASSWORD_LENGTH] = '\0';
}

// Function to check if a password is valid
int is_valid_password(char *password) {
    // Check if the password is at least 8 characters long
    if (strlen(password) < 8) {
        return 0;
    }
    // Check if the password contains at least one uppercase, lowercase, and number
    int has_uppercase = 0, has_lowercase = 0, has_number = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (password[i] >= 'A' && password[i] <= 'Z') {
            has_uppercase = 1;
        } else if (password[i] >= 'a' && password[i] <= 'z') {
            has_lowercase = 1;
        } else if (password[i] >= '0' && password[i] <= '9') {
            has_number = 1;
        }
    }
    if (!has_uppercase || !has_lowercase || !has_number) {
        return 0;
    }
    // Check if the password is not in a dictionary
    FILE *fp = fopen("dictionary.txt", "r");
    if (!fp) {
        return 0;
    }
    char buffer[MAX_PASSWORD_LENGTH + 1];
    while (fgets(buffer, MAX_PASSWORD_LENGTH + 1, fp)) {
        if (strcmp(password, buffer) == 0) {
            return 0;
        }
    }
    fclose(fp);
    return 1;
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a random password
    char password[MAX_PASSWORD_LENGTH + 1];
    generate_password(password);

    // Check if the password is valid
    int valid = is_valid_password(password);
    if (valid) {
        printf("The generated password is valid.\n");
    } else {
        printf("The generated password is not valid.\n");
    }

    return 0;
}