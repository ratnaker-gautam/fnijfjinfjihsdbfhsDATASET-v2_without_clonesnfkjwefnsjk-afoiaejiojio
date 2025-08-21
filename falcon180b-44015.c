//Falcon-180B DATASET v1.0 Category: Password management ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERNAME 50
#define MAX_PASSWORD 100

// Struct to hold user information
typedef struct {
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
} user;

// Function to create a new user
void create_user(user *new_user) {
    printf("Enter username: ");
    scanf("%s", new_user->username);
    printf("Enter password: ");
    scanf("%s", new_user->password);
}

// Function to login
int login(user *user_list, int num_users, char *username, char *password) {
    int i;
    for (i = 0; i < num_users; i++) {
        if (strcmp(user_list[i].username, username) == 0 && strcmp(user_list[i].password, password) == 0) {
            return 1; // Login successful
        }
    }
    return 0; // Login failed
}

// Function to add a user to the list
void add_user(user *user_list, int *num_users) {
    user new_user;
    create_user(&new_user);
    user_list[*num_users] = new_user;
    (*num_users)++;
}

// Main function
int main() {
    user user_list[100]; // Maximum 100 users
    int num_users = 0; // Number of users
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];

    // Initialize with admin user
    strcpy(user_list[0].username, "admin");
    strcpy(user_list[0].password, "admin123");
    num_users = 1;

    int choice;
    while (1) {
        printf("\n1. Login\n2. Create user\n3. Exit\n");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Enter username: ");
            scanf("%s", username);
            printf("Enter password: ");
            scanf("%s", password);

            if (login(user_list, num_users, username, password)) {
                printf("Login successful\n");
            } else {
                printf("Login failed\n");
            }
        } else if (choice == 2) {
            add_user(user_list, &num_users);
        } else if (choice == 3) {
            exit(0);
        }
    }

    return 0;
}