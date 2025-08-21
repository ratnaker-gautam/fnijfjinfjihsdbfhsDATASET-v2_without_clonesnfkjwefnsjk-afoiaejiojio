//LLAMA2-13B DATASET v1.0 Category: Recursive ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORD_LEN 30
#define MAX_USERNAME_LEN 20

// Structure to store user credentials
typedef struct {
    char username[MAX_USERNAME_LEN];
    char password[MAX_PASSWORD_LEN];
} user_credentials_t;

// Function to generate a secure password
void generate_password(user_credentials_t *credentials) {
    int i, j, password_len = 0;
    char password_char[MAX_PASSWORD_LEN];

    // Generate a random password length
    password_len = rand() % 10 + 10;

    // Generate a random password
    for (i = 0; i < password_len; i++) {
        password_char[i] = 'a' + (rand() % 26);
    }

    // Store the generated password in the credentials structure
    strcpy(credentials->password, password_char);
}

// Function to check if the given password matches the stored password
int check_password(user_credentials_t *credentials, char *password) {
    int i, j, password_len = strlen(password);

    // Compare the given password with the stored password
    for (i = 0; i < password_len; i++) {
        if (password[i] != credentials->password[i]) {
            return 0;
        }
    }

    return 1;
}

// Main function
int main() {
    user_credentials_t credentials;

    // Prompt the user to enter their username and password
    printf("Enter your username: ");
    fgets(credentials.username, MAX_USERNAME_LEN, stdin);
    printf("Enter your password: ");
    fgets(credentials.password, MAX_PASSWORD_LEN, stdin);

    // Generate a secure password
    generate_password(&credentials);

    // Print the generated password
    printf("Your secure password is: %s\n", credentials.password);

    // Prompt the user to enter their password again
    printf("Enter your password again: ");
    char password[MAX_PASSWORD_LEN];
    fgets(password, MAX_PASSWORD_LEN, stdin);

    // Check if the entered password matches the stored password
    if (check_password(&credentials, password)) {
        printf("Password matched! Welcome to the secure system.\n");
    } else {
        printf("Password did not match. Please try again.\n");
    }

    return 0;
}