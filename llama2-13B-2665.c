//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_PASSWORDS 10
#define MAX_LENGTH 20

// Structure to store password information
struct password {
    char *username;
    char *password;
    int age;
};

// Function to print a peaceful message
void print_message(const char *message) {
    printf("Peaceful password management system: %s\n", message);
}

// Function to get the user's input
int get_input(const char *prompt, char *buffer, int size) {
    print_message("Welcome to the peaceful password management system!");
    printf("%s", prompt);
    fgets(buffer, size, stdin);
    return 0;
}

// Function to store password information
int store_password(struct password *passwords, int size, const char *username, const char *password) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            passwords[i].password = password;
            passwords[i].age++;
            return 0;
        }
    }
    // If the username doesn't exist, create a new entry
    passwords[size].username = username;
    passwords[size].password = password;
    passwords[size].age = 1;
    size++;
    return 1;
}

// Function to retrieve password information
int retrieve_password(struct password *passwords, int size, const char *username) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            printf("Password for %s: %s\n", username, passwords[i].password);
            return 0;
        }
    }
    printf("No password found for %s\n", username);
    return 1;
}

int main() {
    struct password passwords[MAX_PASSWORDS];
    int size = 0;

    // Initialize the password list
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].username = NULL;
        passwords[i].password = NULL;
        passwords[i].age = 0;
    }

    while (1) {
        // Print the current password list
        print_message("Current password list:");
        for (int i = 0; i < size; i++) {
            printf("   %s (%d)\n", passwords[i].username, passwords[i].age);
        }

        // Ask the user to enter a command
        char command[10];
        get_input("Enter command: ", command, sizeof(command));

        // Handle the command
        if (strcmp(command, "add") == 0) {
            // Add a new password
            char username[MAX_LENGTH];
            char password[MAX_LENGTH];
            get_input("Enter username: ", username, sizeof(username));
            get_input("Enter password: ", password, sizeof(password));
            store_password(passwords, size, username, password);
        } else if (strcmp(command, "retrieve") == 0) {
            // Retrieve a password
            char username[MAX_LENGTH];
            get_input("Enter username: ", username, sizeof(username));
            retrieve_password(passwords, size, username);
        } else if (strcmp(command, "delete") == 0) {
            // Delete a password
            char username[MAX_LENGTH];
            get_input("Enter username: ", username, sizeof(username));
            for (int i = 0; i < size; i++) {
                if (strcmp(passwords[i].username, username) == 0) {
                    passwords[i].password = NULL;
                    passwords[i].age = 0;
                    break;
                }
            }
        } else {
            printf("Invalid command\n");
        }
    }

    return 0;
}