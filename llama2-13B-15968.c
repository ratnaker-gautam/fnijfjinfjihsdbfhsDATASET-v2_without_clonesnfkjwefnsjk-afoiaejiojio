//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORDS 10
#define MAX_USERS 10

// Password struct
typedef struct {
    char *username;
    char *password;
} password_t;

// User struct
typedef struct {
    char *name;
    password_t passwords[MAX_PASSWORDS];
} user_t;

// Global variables
user_t users[MAX_USERS];
int user_count = 0;

// Function to generate a random password
void generate_password(password_t *password) {
    int i, j;
    char c;

    for (i = 0; i < 10; i++) {
        c = 'a' + (rand() % 26);
        password->password[i] = c;
    }

    for (j = 0; j < 10; j++) {
        c = 'A' + (rand() % 26);
        password->password[j] = c;
    }
}

// Function to add a user and their passwords to the list
void add_user(user_t *user, password_t *passwords) {
    int i;

    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (users[user_count].passwords[i].username == NULL) {
            users[user_count].passwords[i] = passwords[i];
            break;
        }
    }

    if (i == MAX_PASSWORDS) {
        printf("Error: No more space for passwords\n");
        return;
    }

    user_count++;
}

// Function to check if a user has a specific password
int check_password(user_t *user, password_t *password) {
    int i;

    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (user->passwords[i].username == password->username &&
                user->passwords[i].password == password->password) {
            return 1;
        }
    }

    return 0;
}

// Function to check if a user has any passwords that match the given password
int has_matching_password(user_t *user, password_t *password) {
    int i;

    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (user->passwords[i].username == password->username) {
            if (strcmp(user->passwords[i].password, password->password) == 0) {
                return 1;
            }
        }
    }

    return 0;
}

int main() {
    int i, j, k;
    password_t passwords[MAX_PASSWORDS];

    // Initialize users and passwords
    for (i = 0; i < MAX_USERS; i++) {
        users[i].name = malloc(10 * sizeof(char));
        for (j = 0; j < 10; j++) {
            users[i].passwords[j].username = malloc(20 * sizeof(char));
            users[i].passwords[j].password = malloc(20 * sizeof(char));
        }
    }

    // Add users and their passwords
    for (i = 0; i < MAX_USERS; i++) {
        for (j = 0; j < 10; j++) {
            generate_password(passwords + j);
            add_user(&users[i], passwords + j);
        }
    }

    // Check if a user has a specific password
    for (i = 0; i < MAX_USERS; i++) {
        for (j = 0; j < 10; j++) {
            if (check_password(&users[i], passwords + j)) {
                printf("User %s has password %s\n", users[i].name, passwords[j].username);
            }
        }
    }

    // Check if a user has any passwords that match the given password
    for (i = 0; i < MAX_USERS; i++) {
        for (j = 0; j < 10; j++) {
            if (has_matching_password(&users[i], passwords + j)) {
                printf("User %s has password %s\n", users[i].name, passwords[j].username);
            }
        }
    }

    // Free memory
    for (i = 0; i < MAX_USERS; i++) {
        for (j = 0; j < 10; j++) {
            free(users[i].passwords[j].username);
            free(users[i].passwords[j].password);
        }
        free(users[i].name);
    }

    return 0;
}