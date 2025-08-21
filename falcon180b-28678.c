//Falcon-180B DATASET v1.0 Category: Password management ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USER 100
#define MAX_PASSWORD_LENGTH 100

struct User {
    char username[MAX_USER];
    char password[MAX_PASSWORD_LENGTH];
};

void addUser(struct User *users, int numUsers, char *username, char *password) {
    if (numUsers == MAX_USER) {
        printf("Error: Maximum number of users reached.\n");
        return;
    }

    strcpy(users[numUsers].username, username);
    strcpy(users[numUsers].password, password);

    numUsers++;
}

void deleteUser(struct User *users, int *numUsers, char *username) {
    int i;

    for (i = 0; i < *numUsers; i++) {
        if (strcmp(users[i].username, username) == 0) {
            *numUsers -= 1;

            for (int j = i; j < *numUsers; j++) {
                users[j] = users[j + 1];
            }

            break;
        }
    }
}

void changePassword(struct User *users, int numUsers, char *username, char *newPassword) {
    int i;

    for (i = 0; i < numUsers; i++) {
        if (strcmp(users[i].username, username) == 0) {
            strcpy(users[i].password, newPassword);

            printf("Password changed successfully.\n");
            break;
        }
    }
}

void login(struct User *users, int numUsers, char *username, char *password) {
    int i;

    for (i = 0; i < numUsers; i++) {
        if (strcmp(users[i].username, username) == 0 && strcmp(users[i].password, password) == 0) {
            printf("Login successful.\n");
            break;
        }
    }
}

int main() {
    struct User users[MAX_USER];
    int numUsers = 0;

    addUser(users, numUsers, "user1", "password1");
    addUser(users, numUsers, "user2", "password2");

    login(users, numUsers, "user1", "password1");
    changePassword(users, numUsers, "user1", "newpassword1");
    login(users, numUsers, "user1", "newpassword1");

    deleteUser(users, &numUsers, "user2");

    return 0;
}