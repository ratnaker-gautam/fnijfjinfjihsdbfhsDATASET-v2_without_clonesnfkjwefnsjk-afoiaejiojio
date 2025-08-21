//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024
#define MAX_ATTEMPTS 3

int main() {
    int attempts = 0;
    char password[MAX_LENGTH];

    do {
        printf("Enter a password (at least 8 characters long): ");
        fgets(password, MAX_LENGTH, stdin);

        // Check if the password is valid
        if (strlen(password) < 8) {
            printf("Password must be at least 8 characters long. Try again.\n");
            attempts++;
            if (attempts >= MAX_ATTEMPTS) {
                printf("Too many attempts. Exiting...\n");
                exit(1);
            }
            continue;
        }

        // Check if the password is already in use
        if (is_password_in_use(password)) {
            printf("That password is already in use. Try again.\n");
            attempts++;
            if (attempts >= MAX_ATTEMPTS) {
                printf("Too many attempts. Exiting...\n");
                exit(1);
            }
            continue;
        }

        // Password is valid, so let the user know
        printf("Great, your password is valid! You may now log in...\n");
        break;
    } while (1);

    return 0;
}

// Function to check if a password is already in use
int is_password_in_use(char *password) {
    // Check if the password is already in use in the password file
    FILE *password_file = fopen("passwords.txt", "r");
    if (password_file == NULL) {
        perror("Error opening passwords file");
        return 1;
    }

    char line[1024];
    while (fgets(line, 1024, password_file) != NULL) {
        if (strcmp(line, password) == 0) {
            fclose(password_file);
            return 1;
        }
    }

    fclose(password_file);
    return 0;
}