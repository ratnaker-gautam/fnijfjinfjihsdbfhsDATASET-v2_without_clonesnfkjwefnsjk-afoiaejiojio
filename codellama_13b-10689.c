//Code Llama-13B DATASET v1.0 Category: System administration ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100

struct user {
    char username[32];
    char password[32];
    char email[64];
    char phone[16];
};

struct user users[MAX_USERS];

void print_users() {
    for (int i = 0; i < MAX_USERS; i++) {
        printf("User %d: %s, %s, %s, %s\n", i, users[i].username, users[i].password, users[i].email, users[i].phone);
    }
}

int add_user(char *username, char *password, char *email, char *phone) {
    for (int i = 0; i < MAX_USERS; i++) {
        if (strcmp(users[i].username, "") == 0) {
            strcpy(users[i].username, username);
            strcpy(users[i].password, password);
            strcpy(users[i].email, email);
            strcpy(users[i].phone, phone);
            return 1;
        }
    }
    return 0;
}

int remove_user(char *username) {
    for (int i = 0; i < MAX_USERS; i++) {
        if (strcmp(users[i].username, username) == 0) {
            memset(&users[i], 0, sizeof(struct user));
            return 1;
        }
    }
    return 0;
}

int main() {
    // Add users
    add_user("user1", "password1", "user1@example.com", "1234567890");
    add_user("user2", "password2", "user2@example.com", "0987654321");
    add_user("user3", "password3", "user3@example.com", "9876543210");

    // Remove user
    remove_user("user2");

    // Print users
    print_users();

    return 0;
}