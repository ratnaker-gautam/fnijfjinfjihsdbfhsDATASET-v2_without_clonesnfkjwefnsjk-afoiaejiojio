//Code Llama-13B DATASET v1.0 Category: System administration ; Style: retro
// Retro-style C System Administration Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100

// User structure
typedef struct {
    char name[30];
    char password[30];
    int access_level;
} User;

// Users array
User users[MAX_USERS];

// Function to add a user
void add_user(char *name, char *password, int access_level) {
    // Find an empty spot in the users array
    int i;
    for (i = 0; i < MAX_USERS; i++) {
        if (users[i].name[0] == '\0') {
            break;
        }
    }

    // Add the user to the array
    strcpy(users[i].name, name);
    strcpy(users[i].password, password);
    users[i].access_level = access_level;
}

// Function to authenticate a user
int authenticate(char *name, char *password) {
    // Find the user in the users array
    int i;
    for (i = 0; i < MAX_USERS; i++) {
        if (strcmp(users[i].name, name) == 0) {
            break;
        }
    }

    // Check if the user was found and if the password matches
    if (i < MAX_USERS && strcmp(users[i].password, password) == 0) {
        return users[i].access_level;
    }

    return 0;
}

// Function to display the users
void display_users() {
    // Print the header
    printf("Name\tPassword\tAccess Level\n");

    // Print the users
    int i;
    for (i = 0; i < MAX_USERS; i++) {
        if (users[i].name[0] != '\0') {
            printf("%s\t%s\t%d\n", users[i].name, users[i].password, users[i].access_level);
        }
    }
}

// Main function
int main() {
    // Add some users
    add_user("John", "password1", 1);
    add_user("Jane", "password2", 2);
    add_user("Bob", "password3", 3);

    // Authenticate a user
    int access_level = authenticate("Jane", "password2");
    if (access_level == 0) {
        printf("Access denied.\n");
    } else {
        printf("Access granted with access level %d.\n", access_level);
    }

    // Display the users
    display_users();

    return 0;
}