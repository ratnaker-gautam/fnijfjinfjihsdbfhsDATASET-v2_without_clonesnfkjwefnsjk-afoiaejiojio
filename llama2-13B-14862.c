//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_MAX_LENGTH 20
#define MAX_USERS 100

typedef struct {
    char *username;
    char *password;
} user_info;

user_info users[MAX_USERS];
int num_users = 0;

void init_users() {
    int i;
    for (i = 0; i < MAX_USERS; i++) {
        users[i].username = NULL;
        users[i].password = NULL;
    }
}

void add_user(const char *username, const char *password) {
    int i;
    for (i = 0; i < num_users; i++) {
        if (strcmp(users[i].username, username) == 0) {
            // User already exists, update the password
            free(users[i].password);
            users[i].password = strdup(password);
            return;
        }
    }
    // User does not exist, add it to the array
    if (num_users == MAX_USERS) {
        printf("Error: Maximum number of users reached\n");
        return;
    }
    users[num_users].username = strdup(username);
    users[num_users].password = strdup(password);
    num_users++;
}

void get_password(const char *username) {
    int i;
    for (i = 0; i < num_users; i++) {
        if (strcmp(users[i].username, username) == 0) {
            printf("Password for %s: %s\n", username, users[i].password);
            return;
        }
    }
    printf("Error: User not found\n");
}

void main() {
    srand(time(NULL));
    init_users();

    char *username, *password;
    printf("Add users and passwords:\n");
    while (1) {
        printf("Username: ");
        scanf("%s", username);
        printf("Password: ");
        scanf("%s", password);
        add_user(username, password);
    }

    printf("\nGet password for user: ");
    scanf("%s", username);
    get_password(username);

    return 0;
}