//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define a function to check the strength of a password
int check_password_strength(char *password) {
    // Define variables to store the length and strength of the password
    int length = strlen(password);
    int strength = 0;

    // Check the length of the password
    if (length >= 8) {
        strength++;
    }

    // Check for uppercase letters
    int has_uppercase = 0;
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
            break;
        }
    }
    if (has_uppercase) {
        strength++;
    }

    // Check for lowercase letters
    int has_lowercase = 0;
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            has_lowercase = 1;
            break;
        }
    }
    if (has_lowercase) {
        strength++;
    }

    // Check for numbers
    int has_numbers = 0;
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            has_numbers = 1;
            break;
        }
    }
    if (has_numbers) {
        strength++;
    }

    // Check for special characters
    int has_special_chars = 0;
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            has_special_chars = 1;
            break;
        }
    }
    if (has_special_chars) {
        strength++;
    }

    // Check for sequential letters
    int has_sequential_letters = 0;
    for (int i = 0; i < length - 1; i++) {
        if (isalpha(password[i]) && isalpha(password[i + 1]) && abs(password[i] - password[i + 1]) <= 1) {
            has_sequential_letters = 1;
            break;
        }
    }
    if (has_sequential_letters) {
        strength--;
    }

    return strength;
}

// Define a function to display the password strength
void display_password_strength(int strength) {
    switch (strength) {
        case 0:
            printf("Password is too weak\n");
            break;
        case 1:
            printf("Password is weak\n");
            break;
        case 2:
            printf("Password is average\n");
            break;
        case 3:
            printf("Password is strong\n");
            break;
        case 4:
            printf("Password is very strong\n");
            break;
        default:
            printf("Invalid password\n");
    }
}

// Define a function to get a password from the user
char *get_password() {
    char *password = malloc(100);
    if (password == NULL) {
        printf("Failed to allocate memory for password\n");
        return NULL;
    }
    printf("Enter a password: ");
    fgets(password, 100, stdin);
    return password;
}

// Define a function to check the password and display its strength
void check_password() {
    char *password = get_password();
    if (password == NULL) {
        return;
    }
    int strength = check_password_strength(password);
    display_password_strength(strength);
    free(password);
}

// Main function
int main() {
    while (1) {
        check_password();
    }
    return 0;
}