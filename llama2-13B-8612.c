//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

// Structure to store password information
typedef struct {
    char *password;
    int attempts;
} password_info;

// Function to generate a password
void generate_password(password_info *pi) {
    int i, j;
    char password[50];

    // Generate a password of length 50
    for (i = 0; i < 50; i++) {
        password[i] = 'a' + (rand() % 26);
    }

    // Store the password in the password_info structure
    pi->password = password;

    // Increment the number of attempts
    pi->attempts++;
}

// Function to check if the password is correct
int check_password(password_info *pi, char *password) {
    int i, j;

    // Compare the entered password with the stored password
    for (i = 0; i < strlen(pi->password); i++) {
        if (pi->password[i] != password[i]) {
            return 0;
        }
    }

    // If the passwords match, return 1
    return 1;
}

// Function to login to the password management system
int login(password_info *pi) {
    char password[50];

    // Prompt the user to enter their password
    printf("Enter your password: ");
    fgets(password, 50, stdin);

    // Check if the password is correct
    if (!check_password(pi, password)) {
        // Increment the number of attempts
        pi->attempts++;

        // If the number of attempts exceeds the maximum, display an error message
        if (pi->attempts >= MAX_ATTEMPTS) {
            printf("Incorrect password. Access denied.\n");
            return 0;
        }

        // Otherwise, display a hint and ask the user to try again
        printf("Hint: Your password is too short. Try again.\n");
        return 1;
    }

    // If the password is correct, display a success message
    printf("Access granted.\n");
    return 1;
}

int main() {
    password_info pi[MAX_PASSWORDS];
    int i;

    // Initialize the password_info structures with random passwords
    for (i = 0; i < MAX_PASSWORDS; i++) {
        generate_password(&pi[i]);
    }

    // Loop until the user logs out
    while (1) {
        // Display the list of passwords
        for (i = 0; i < MAX_PASSWORDS; i++) {
            printf("%d: %s\n", i + 1, pi[i].password);
        }

        // Ask the user to select a password
        int selection = getchar();

        // If the user selects a password, login to the system
        if (selection >= 1 && selection <= MAX_PASSWORDS) {
            if (login(&pi[selection - 1])) {
                break;
            }
        }

        // If the user fails to login, display an error message
        else {
            printf("Invalid selection. Access denied.\n");
        }
    }

    return 0;
}