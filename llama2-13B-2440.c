//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

// Structure to store password information
typedef struct {
    char *username;
    char *password;
    int attempts;
} password_info;

// Function to generate a password
void generate_password(password_info *pwd) {
    int length = 10; // Password length
    char c;
    do {
        c = 'a' + (rand() % 26); // Generate a random letter
    } while (strchr("aeiouy", c)); // Reject invalid letters
    pwd->password = malloc(length * sizeof(char));
    for (int i = 0; i < length; i++) {
        pwd->password[i] = c;
    }
}

// Function to check if the password is correct
int check_password(password_info *pwd, char *input) {
    int i = 0;
    while (pwd->password[i] != '\0' && input[i] != '\0') {
        if (pwd->password[i] != input[i]) {
            return 0; // Password does not match
        }
        i++;
    }
    return 1; // Password matches
}

// Function to store the password and username
void store_password(password_info *pwd, char *username, char *password) {
    pwd->username = username;
    pwd->password = password;
    pwd->attempts = 0;
}

// Function to display the password and username
void display_password(password_info *pwd) {
    printf("Password: %s\n", pwd->password);
    printf("Username: %s\n", pwd->username);
}

int main() {
    // Create an array to store the password information
    password_info passwords[MAX_PASSWORDS];

    // Initialize the password information
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].username = malloc(20 * sizeof(char));
        passwords[i].password = malloc(20 * sizeof(char));
        passwords[i].attempts = 0;
    }

    // Prompt the user to enter their username and password
    printf("Welcome to Happy Password Management!\n");
    printf("Please enter your username: ");
    char *username = malloc(20 * sizeof(char));
    fgets(username, 20, stdin);

    // Generate a password and store it in the array
    generate_password(&passwords[0]);
    store_password(&passwords[0], username, passwords[0].password);

    // Display the password and username
    display_password(&passwords[0]);

    // Loop until the user correctly enters their password
    while (1) {
        // Prompt the user to enter their password
        printf("Please enter your password: ");
        char *password = malloc(20 * sizeof(char));
        fgets(password, 20, stdin);

        // Check if the password is correct
        int correct = check_password(&passwords[0], password);
        if (correct) {
            break; // Password is correct, exit the loop
        }

        // Increment the number of attempts
        passwords[0].attempts++;

        // Display the number of attempts and the password
        printf("You have %d attempts left\n", passwords[0].attempts);
        display_password(&passwords[0]);
    }

    // Free the memory allocated for the password and username
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        free(passwords[i].password);
        free(passwords[i].username);
    }

    return 0; // Program completed successfully
}