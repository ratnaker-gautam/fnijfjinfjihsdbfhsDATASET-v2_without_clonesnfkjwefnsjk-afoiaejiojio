//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>

#define MAX_USERS 50
#define MAX_USERNAME 30
#define MAX_FILENAME 256

typedef struct {
    char username[MAX_USERNAME];
    int isLogged;
} User;

User users[MAX_USERS];
int userCount = 0;

void addUser(char *username) {
    if (userCount < MAX_USERS) {
        strcpy(users[userCount].username, username);
        users[userCount].isLogged = 0; // User starts as not logged in.
        userCount++;
        printf("User '%s' added successfully!\n", username);
    } else {
        printf("Cannot add more users, limit reached!\n");
    }
}

void listUsers() {
    printf("\n*** Registered Users ***\n");
    for (int i = 0; i < userCount; i++) {
        printf("Username: %s | Status: %s\n", users[i].username, users[i].isLogged ? "Logged in" : "Logged out");
    }
    printf("-------------------------\n");
}

void loginUser(char *username) {
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0) {
            if (users[i].isLogged) {
                printf("User '%s' is already logged in!\n", username);
            } else {
                users[i].isLogged = 1;
                printf("User '%s' logged in successfully!\n", username);
            }
            return;
        }
    }
    printf("User '%s' not found!\n", username);
}

void logoutUser(char *username) {
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0) {
            if (users[i].isLogged) {
                users[i].isLogged = 0;
                printf("User '%s' logged out successfully!\n", username);
            } else {
                printf("User '%s' is already logged out!\n", username);
            }
            return;
        }
    }
    printf("User '%s' not found!\n", username);
}

void createFile(char *filename) {
    FILE *file = fopen(filename, "w");
    if (file) {
        fprintf(file, "This file was created through the C System Administration program! :O\n");
        fclose(file);
        printf("File '%s' created successfully!\n", filename);
    } else {
        printf("Error creating file '%s'!\n", filename);
    }
}

void deleteFile(char *filename) {
    if (remove(filename) == 0) {
        printf("File '%s' deleted successfully!\n", filename);
    } else {
        printf("Error deleting file '%s'!\n", filename);
    }
}

void navigateShell() {
    char command[256];
    printf("\n*** Welcome to Shock Shell! ***\n");
    
    while (1) {
        printf(">>> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character
        
        if (strcmp(command, "exit") == 0) {
            printf("Exiting Shock Shell... Goodbye! 😱\n");
            break;
        }
        
        system(command);
    }
}

int main() {
    char command[100];
    
    while (1) {
        printf("Enter command (adduser, listusers, login, logout, createfile, deletefile, shell, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            printf("Shutting down system administration program... 😲\n");
            break;
        } else if (strncmp(command, "adduser ", 8) == 0) {
            addUser(command + 8);
        } else if (strcmp(command, "listusers") == 0) {
            listUsers();
        } else if (strncmp(command, "login ", 6) == 0) {
            loginUser(command + 6);
        } else if (strncmp(command, "logout ", 7) == 0) {
            logoutUser(command + 7);
        } else if (strncmp(command, "createfile ", 12) == 0) {
            createFile(command + 12);
        } else if (strncmp(command, "deletefile ", 12) == 0) {
            deleteFile(command + 12);
        } else if (strcmp(command, "shell") == 0) {
            navigateShell();
        } else {
            printf("Unknown command... Try again! 😱\n");
        }
    }
    
    return 0;
}