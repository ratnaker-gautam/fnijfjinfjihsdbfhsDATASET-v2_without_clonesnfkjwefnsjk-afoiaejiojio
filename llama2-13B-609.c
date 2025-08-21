//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define PASSWORD_LENGTH 20
#define MAX_USERS 10

// Structure to store user information
typedef struct {
    char name[50];
    char password[PASSWORD_LENGTH];
} user_t;

// Function to generate a random password
void generate_password(char *password) {
    int i, j;
    for (i = 0; i < PASSWORD_LENGTH; i++) {
        password[i] = 'a' + (rand() % 26);
    }
}

// Function to check if the password matches
int check_password(char *password, char *input) {
    int i, j;
    for (i = 0; i < PASSWORD_LENGTH; i++) {
        if (password[i] != input[i]) {
            return 0;
        }
    }
    return 1;
}

// Function to store user information
void add_user(user_t *users, int *num_users, char *name, char *password) {
    int i;
    for (i = 0; i < *num_users; i++) {
        if (strcmp(users[i].name, name) != 0) {
            break;
        }
    }
    if (i == *num_users) {
        printf("User already exists.\n");
        return;
    }
    strcpy(users[i].name, name);
    strcpy(users[i].password, password);
    (*num_users)++;
}

// Function to retrieve user information
user_t *get_user(user_t *users, int *num_users, char *name) {
    int i;
    for (i = 0; i < *num_users; i++) {
        if (strcmp(users[i].name, name) == 0) {
            return &users[i];
        }
    }
    return NULL;
}

int main() {
    int num_users = 0;
    user_t users[MAX_USERS];
    char name[50];
    char password[PASSWORD_LENGTH];

    // Initialize user list
    for (int i = 0; i < MAX_USERS; i++) {
        users[i].name[0] = '\0';
        users[i].password[0] = '\0';
    }

    // Add users
    while (1) {
        printf("Add user: ");
        fgets(name, 50, stdin);
        if (name[0] == '\n') {
            break;
        }
        add_user(&users, &num_users, name, password);
    }

    // Retrieve user information
    printf("User list:\n");
    for (int i = 0; i < num_users; i++) {
        printf("Name: %s, Password: %s\n", users[i].name, users[i].password);
    }

    // Check password
    char correct_password[PASSWORD_LENGTH];
    generate_password(correct_password);
    int found = 0;
    for (int i = 0; i < num_users; i++) {
        if (check_password(users[i].password, correct_password)) {
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Incorrect password.\n");
    }

    return 0;
}