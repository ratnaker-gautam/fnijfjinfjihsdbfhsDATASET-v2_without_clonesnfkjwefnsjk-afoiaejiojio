//Falcon-180B DATASET v1.0 Category: Password management ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_PASSWORDS 1000
#define MAX_PASSWORD_LENGTH 50

// User struct
typedef struct {
    char username[20];
    char password[MAX_PASSWORD_LENGTH];
} User;

// Function to hash passwords
void hashPassword(char* password, int length) {
    int i = 0;
    while (i < length) {
        password[i] = password[i] ^ 0x36;
        i++;
    }
}

// Function to compare hashed passwords
int comparePasswords(char* password1, char* password2) {
    int i = 0;
    while (i < strlen(password1) && i < strlen(password2)) {
        if (password1[i]!= password2[i]) {
            return 0;
        }
        i++;
    }
    return 1;
}

// Function to add a user
void addUser(User* users, int numUsers, char* username, char* password) {
    int i = 0;
    while (i < numUsers && strcmp(users[i].username, username)!= 0) {
        i++;
    }
    if (i == numUsers) {
        printf("User not found.\n");
        return;
    }
    strcpy(users[i].password, password);
    hashPassword(users[i].password, strlen(users[i].password));
    printf("User added successfully.\n");
}

// Function to login
void login(User* users, int numUsers, char* username, char* password) {
    int i = 0;
    while (i < numUsers && strcmp(users[i].username, username)!= 0) {
        i++;
    }
    if (i == numUsers) {
        printf("User not found.\n");
        return;
    }
    if (comparePasswords(users[i].password, password)) {
        printf("Login successful.\n");
    } else {
        printf("Incorrect password.\n");
    }
}

int main() {
    User users[MAX_USERS];
    int numUsers = 0;

    // Initialize users
    strcpy(users[0].username, "admin");
    strcpy(users[0].password, "password");
    hashPassword(users[0].password, strlen(users[0].password));
    numUsers++;

    // Example usage
    addUser(users, numUsers, "user1", "password1");
    login(users, numUsers, "user1", "password1");

    return 0;
}