//GEMINI-pro DATASET v1.0 Category: Password management ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct user {
    char username[20];
    char password[20];
    int account_id;
};

struct password_manager {
    struct user users[100];
    int num_users;
};

struct password_manager password_manager;

void add_user(char *username, char *password) {
    if (password_manager.num_users == 100) {
        printf("Error: Password manager is full.\n");
        return;
    }

    strcpy(password_manager.users[password_manager.num_users].username, username);
    strcpy(password_manager.users[password_manager.num_users].password, password);
    password_manager.users[password_manager.num_users].account_id = password_manager.num_users;
    password_manager.num_users++;
}

void delete_user(int account_id) {
    int i;

    for (i = 0; i < password_manager.num_users; i++) {
        if (password_manager.users[i].account_id == account_id) {
            strcpy(password_manager.users[i].username, "");
            strcpy(password_manager.users[i].password, "");
            password_manager.users[i].account_id = -1;
            break;
        }
    }
}

void change_password(int account_id, char *new_password) {
    int i;

    for (i = 0; i < password_manager.num_users; i++) {
        if (password_manager.users[i].account_id == account_id) {
            strcpy(password_manager.users[i].password, new_password);
            break;
        }
    }
}

void print_users() {
    int i;

    for (i = 0; i < password_manager.num_users; i++) {
        printf("Account ID: %d\n", password_manager.users[i].account_id);
        printf("Username: %s\n", password_manager.users[i].username);
        printf("Password: %s\n\n", password_manager.users[i].password);
    }
}

int main() {
    add_user("admin", "password");
    add_user("user1", "password1");
    add_user("user2", "password2");

    print_users();

    change_password(1, "new_password");

    print_users();

    delete_user(2);

    print_users();

    return 0;
}