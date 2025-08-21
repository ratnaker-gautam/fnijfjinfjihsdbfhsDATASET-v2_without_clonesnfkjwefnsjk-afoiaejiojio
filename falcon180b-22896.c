//Falcon-180B DATASET v1.0 Category: System administration ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_USERNAME_LENGTH 32
#define MAX_PASSWORD_LENGTH 64
#define MAX_COMMAND_LENGTH 256

typedef struct {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    char command[MAX_COMMAND_LENGTH];
} user_t;

void initialize_user(user_t* user) {
    strcpy(user->username, "");
    strcpy(user->password, "");
    strcpy(user->command, "");
}

bool authenticate_user(user_t* user) {
    char input_password[MAX_PASSWORD_LENGTH];
    printf("Enter password for %s: ", user->username);
    fgets(input_password, MAX_PASSWORD_LENGTH, stdin);
    input_password[strcspn(input_password, "\n")] = '\0'; // Remove newline character
    if (strcmp(user->password, input_password) == 0) {
        return true;
    } else {
        printf("Authentication failed.\n");
        return false;
    }
}

bool execute_command(user_t* user) {
    printf("Enter command: ");
    fgets(user->command, MAX_COMMAND_LENGTH, stdin);
    user->command[strcspn(user->command, "\n")] = '\0'; // Remove newline character

    char* token = strtok(user->command, " ");
    if (token == NULL) {
        printf("Invalid command.\n");
        return false;
    } else if (strcmp(token, "exit") == 0) {
        printf("Exiting...\n");
        return true;
    } else if (strcmp(token, "ls") == 0) {
        system("ls");
    } else {
        printf("Invalid command.\n");
        return false;
    }
}

int main() {
    user_t admin;
    initialize_user(&admin);
    strcpy(admin.username, "admin");
    strcpy(admin.password, "password");

    while (true) {
        printf("Enter username: ");
        fgets(admin.username, MAX_USERNAME_LENGTH, stdin);
        admin.username[strcspn(admin.username, "\n")] = '\0'; // Remove newline character

        if (strcmp(admin.username, "admin") == 0) {
            printf("Enter password: ");
            if (authenticate_user(&admin)) {
                while (true) {
                    execute_command(&admin);
                }
            }
        } else {
            printf("Invalid username.\n");
        }
    }

    return 0;
}