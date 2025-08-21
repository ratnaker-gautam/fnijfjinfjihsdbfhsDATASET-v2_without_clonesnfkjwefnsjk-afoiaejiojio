//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_LENGTH 20
#define MAX_ATTEMPTS 5

typedef struct {
    char password[PASSWORD_LENGTH];
    int attempts;
} user_info;

user_info users[5];

void register_user(char *username, char *password) {
    int i;
    for (i = 0; i < 5; i++) {
        if (strcmp(users[i].password, password) == 0) {
            printf("User %s already exists, choosing a new password...\n", username);
            do {
                printf("Enter a new password: ");
                fgets(users[i].password, PASSWORD_LENGTH, stdin);
            } while (strlen(users[i].password) < PASSWORD_LENGTH);
            break;
        }
    }
    if (i == 5) {
        printf("Too many users, cannot register more\n");
        return;
    }
    users[i].attempts = 0;
    strcpy(users[i].password, password);
    printf("User %s registered successfully\n", username);
}

int check_password(char *username, char *password) {
    int i;
    for (i = 0; i < 5; i++) {
        if (strcmp(users[i].password, password) == 0) {
            return i;
        }
    }
    return -1;
}

void login_user(char *username, char *password) {
    int i = check_password(username, password);
    if (i != -1) {
        printf("User %s logged in successfully\n", username);
    } else {
        printf("Invalid password or username\n");
    }
}

void logout_user(char *username) {
    int i = -1;
    for (i = 0; i < 5; i++) {
        if (strcmp(users[i].password, "") == 0) {
            break;
        }
    }
    if (i != -1) {
        printf("User %s logged out successfully\n", username);
    } else {
        printf("User %s not found\n", username);
    }
}

int main() {
    char username[50];
    char password[50];
    int attempts = 0;

    srand(time(NULL));

    while (1) {
        printf("Welcome to the password manager!\n");
        printf("Please enter your username: ");
        fgets(username, 50, stdin);
        if (username[0] == '\0') {
            break;
        }

        printf("Please enter your password: ");
        fgets(password, 50, stdin);
        if (password[0] == '\0') {
            break;
        }

        int user_id = check_password(username, password);
        if (user_id != -1) {
            login_user(username, password);
        } else {
            printf("Invalid password or username\n");
            attempts++;
            if (attempts > MAX_ATTEMPTS) {
                logout_user(username);
                break;
            }
        }
    }

    return 0;
}