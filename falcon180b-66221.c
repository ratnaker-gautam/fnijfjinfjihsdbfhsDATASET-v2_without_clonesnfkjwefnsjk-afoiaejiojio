//Falcon-180B DATASET v1.0 Category: Password management ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 50

struct user {
    char username[MAX_PASSWORDS];
    char password[MAX_PASSWORDS][MAX_PASSWORD_LENGTH];
    int num_passwords;
};

void create_user(struct user* u, char* username) {
    strcpy(u->username, username);
    u->num_passwords = 0;
}

void add_password(struct user* u, char* password) {
    strcpy(u->password[u->num_passwords], password);
    u->num_passwords++;
}

int authenticate(struct user* u, char* username, char* password) {
    if (strcmp(username, u->username) == 0) {
        for (int i = 0; i < u->num_passwords; i++) {
            if (strcmp(password, u->password[i]) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    struct user users[MAX_USERS];
    int num_users = 0;

    // create a new user
    create_user(&users[num_users], "admin");
    num_users++;

    // add a password for the admin user
    add_password(&users[num_users - 1], "password");

    // authenticate the admin user
    if (authenticate(&users[num_users - 1], "admin", "password")) {
        printf("Authentication successful!\n");
    } else {
        printf("Authentication failed.\n");
    }

    return 0;
}