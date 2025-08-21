//Falcon2-11B DATASET v1.0 Category: Password management ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100
#define MAX_USERS 10

typedef struct {
    char username[MAX_LENGTH];
    char password[MAX_LENGTH];
    int login_attempts;
    char error_msg[MAX_LENGTH];
} User;

User users[MAX_USERS];
int user_count = 0;

void add_user(char* username, char* password) {
    if (user_count >= MAX_USERS) {
        printf("Maximum number of users reached. Cannot add more.\n");
        return;
    }

    strncpy(users[user_count].username, username, MAX_LENGTH);
    strncpy(users[user_count].password, password, MAX_LENGTH);
    users[user_count].login_attempts = 0;
    users[user_count].error_msg[0] = '\0';

    user_count++;
}

void remove_user(int index) {
    if (index < 0 || index >= user_count) {
        printf("Invalid user index.\n");
        return;
    }

    for (int i = index; i < user_count - 1; i++) {
        strcpy(users[i].username, users[i + 1].username);
        strcpy(users[i].password, users[i + 1].password);
    }

    user_count--;
}

void print_users() {
    printf("Username\tPassword\tLogin Attempts\tError Message\n");
    for (int i = 0; i < user_count; i++) {
        printf("%s\t%s\t%d\t%s\n", users[i].username, users[i].password,
               users[i].login_attempts, users[i].error_msg);
    }
}

void authenticate_user(int index) {
    if (index < 0 || index >= user_count) {
        printf("Invalid user index.\n");
        return;
    }

    char* password = users[index].password;
    if (strcmp(password, users[index].username) == 0) {
        printf("Successfully authenticated as %s.\n", users[index].username);
        users[index].login_attempts = 0;
        users[index].error_msg[0] = '\0';
    } else {
        users[index].login_attempts++;
        if (users[index].login_attempts < 3) {
            strcpy(users[index].error_msg, "Incorrect password.");
        } else if (users[index].login_attempts == 3) {
            strcpy(users[index].error_msg, "Maximum login attempts reached.");
        } else {
            strcpy(users[index].error_msg, "Invalid user.");
        }
        printf("Failed to authenticate as %s. %s\n", users[index].username,
               users[index].error_msg);
    }
}

int main() {
    char* username = "admin";
    char* password = "admin123";

    add_user(username, password);

    authenticate_user(0);

    print_users();

    remove_user(0);

    authenticate_user(0);

    print_users();

    return 0;
}