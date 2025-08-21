//Falcon-180B DATASET v1.0 Category: System administration ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_PASSWORD_LENGTH 20

typedef struct {
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    int user_id;
} user_t;

user_t users[MAX_USERS];
int num_users = 0;

void add_user(char* username, char* password) {
    if (num_users >= MAX_USERS) {
        printf("Error: Maximum number of users reached\n");
        return;
    }

    strcpy(users[num_users].username, username);
    strcpy(users[num_users].password, password);

    num_users++;
}

int authenticate_user(char* username, char* password) {
    for (int i = 0; i < num_users; i++) {
        if (strcmp(users[i].username, username) == 0 && strcmp(users[i].password, password) == 0) {
            return i;
        }
    }

    return -1; // User not found
}

int main() {
    add_user("admin", "password");
    add_user("user1", "password1");

    int user_id = authenticate_user("admin", "password");
    if (user_id!= -1) {
        printf("User %s logged in successfully\n", users[user_id].username);
    } else {
        printf("User not found or incorrect password\n");
    }

    return 0;
}