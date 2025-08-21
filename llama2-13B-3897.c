//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORDS 10
#define MAX_USERS 5

// Structure to store password information
typedef struct {
    char *username;
    char *password;
} password_info;

// Function to store password in the password list
void add_password(password_info *passwords, int num_passwords, char *username, char *password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached\n");
        return;
    }
    passwords[num_passwords].username = username;
    passwords[num_passwords].password = password;
    num_passwords++;
}

// Function to retrieve password from the password list
char *get_password(password_info *passwords, int num_passwords, char *username) {
    int i;
    for (i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            return passwords[i].password;
        }
    }
    return NULL;
}

// Function to check if a password is valid
int check_password(password_info *passwords, int num_passwords, char *username, char *password) {
    int i;
    for (i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0 && strcmp(passwords[i].password, password) == 0) {
            return 1;
        }
    }
    return 0;
}

int main() {
    password_info passwords[MAX_PASSWORDS];
    int num_passwords = 0;

    // Add some sample passwords
    add_password(passwords, num_passwords, "user1", "password1");
    add_password(passwords, num_passwords, "user2", "password2");
    add_password(passwords, num_passwords, "user3", "password3");

    // Retrieve a password
    char *password = get_password(passwords, num_passwords, "user1");
    if (password != NULL) {
        printf("Retrieved password: %s\n", password);
    } else {
        printf("No password found for user1\n");
    }

    // Check if a password is valid
    if (check_password(passwords, num_passwords, "user1", "password1")) {
        printf("Password is valid\n");
    } else {
        printf("Password is invalid\n");
    }

    return 0;
}