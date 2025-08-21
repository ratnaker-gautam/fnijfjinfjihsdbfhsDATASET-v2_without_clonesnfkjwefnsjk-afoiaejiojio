//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: Sherlock Holmes
/*
 * C Password Strength Checker
 *
 * This program checks the strength of a given password and provides a
 * score based on its complexity.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to check the strength of a password
int check_password_strength(char *password) {
    // Declare and initialize local variables
    int score = 0;
    int len = strlen(password);
    int num_digits = 0;
    int num_lowercase = 0;
    int num_uppercase = 0;
    int num_special = 0;

    // Check the length of the password
    if (len < 8) {
        score = 0;
    } else if (len < 12) {
        score = 1;
    } else {
        score = 2;
    }

    // Check for digits, lowercase, uppercase, and special characters
    for (int i = 0; i < len; i++) {
        if (password[i] >= '0' && password[i] <= '9') {
            num_digits++;
        } else if (password[i] >= 'a' && password[i] <= 'z') {
            num_lowercase++;
        } else if (password[i] >= 'A' && password[i] <= 'Z') {
            num_uppercase++;
        } else if (password[i] >= '!' && password[i] <= '/') {
            num_special++;
        }
    }

    // Check for a mix of characters
    if (num_digits > 0 && num_lowercase > 0 && num_uppercase > 0 && num_special > 0) {
        score += 2;
    }

    // Return the score
    return score;
}

// Function to display the password strength
void display_password_strength(int score) {
    // Declare and initialize local variables
    char *strength = "";

    // Determine the password strength
    if (score == 0) {
        strength = "Very weak";
    } else if (score == 1) {
        strength = "Weak";
    } else if (score == 2) {
        strength = "Medium";
    } else if (score == 3) {
        strength = "Strong";
    } else {
        strength = "Very strong";
    }

    // Print the password strength
    printf("The password strength is: %s\n", strength);
}

// Main function
int main() {
    // Declare and initialize local variables
    char password[100];

    // Get the password from the user
    printf("Enter a password: ");
    fgets(password, 100, stdin);

    // Check the strength of the password
    int score = check_password_strength(password);

    // Display the password strength
    display_password_strength(score);

    return 0;
}