//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: peaceful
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

// Function to generate a random password
char *generate_password(int len) {
    static const char alphanum[] = "0123456789abcdefghijklmnopqrstuvwxyz";
    char *password = malloc(len * sizeof(char));
    for (int i = 0; i < len; i++) {
        password[i] = alphanum[rand() % (sizeof(alphanum) - 1)];
    }
    return password;
}

// Function to check if the given password is correct
int check_password(password_info *user, char *password) {
    int attempts = user->attempts;
    if (strcmp(password, user->password) == 0) {
        return 1; // Password is correct
    } else if (attempts < MAX_ATTEMPTS) {
        user->attempts++; // Increment attempts
        return 0; // Try again
    } else {
        return -1; // Too many attempts
    }
}

// Function to store and retrieve password information
void store_password(password_info *user, char *username, char *password) {
    user->username = username;
    user->password = password;
    user->attempts = 0;
}

password_info users[MAX_PASSWORDS];

int main() {
    // Initialize users
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        users[i].username = malloc(20 * sizeof(char));
        users[i].password = malloc(20 * sizeof(char));
        users[i].attempts = 0;
    }

    // Prompt user to enter information
    printf("Enter your username: ");
    scanf("%19s", users[0].username);
    printf("Enter your password: ");
    scanf("%19s", users[0].password);

    // Store password information
    store_password(users, users[0].username, users[0].password);

    // Print password information
    printf("Your password information:\n");
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        printf("Username: %s\n", users[i].username);
        printf("Password: %s\n", users[i].password);
        printf("Attempts: %d\n", users[i].attempts);
    }

    // Ask user to enter commands
    do {
        printf("Enter a command (q to quit): ");
        char command[20];
        scanf("%19s", command);

        // Handle commands
        if (strcmp(command, "q") == 0) {
            break; // Quit program
        } else if (strcmp(command, "list") == 0) {
            // Print password information
            for (int i = 0; i < MAX_PASSWORDS; i++) {
                printf("Username: %s\n", users[i].username);
                printf("Password: %s\n", users[i].password);
                printf("Attempts: %d\n", users[i].attempts);
            }
        } else if (strcmp(command, "add") == 0) {
            // Add a new user
            int user_index = rand() % MAX_PASSWORDS;
            char *username = malloc(20 * sizeof(char));
            char *password = generate_password(20);
            store_password(users, username, password);
            printf("New user added: %s\n", username);
        } else if (strcmp(command, "remove") == 0) {
            // Remove a user
            int user_index = rand() % MAX_PASSWORDS;
            free(users[user_index].username);
            free(users[user_index].password);
            users[user_index].username = NULL;
            users[user_index].password = NULL;
            users[user_index].attempts = 0;
            printf("User removed\n");
        } else if (strcmp(command, "login") == 0) {
            // Login to the system
            int user_index = rand() % MAX_PASSWORDS;
            char *username = users[user_index].username;
            char *password = users[user_index].password;
            if (check_password(users + user_index, password)) {
                printf("Logged in as %s\n", username);
            } else {
                printf("Incorrect password\n");
            }
        } else {
            printf("Invalid command\n");
        }
    } while (1);

    return 0;
}