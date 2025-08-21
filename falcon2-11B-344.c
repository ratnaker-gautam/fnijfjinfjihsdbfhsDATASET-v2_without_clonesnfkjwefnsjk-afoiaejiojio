//Falcon2-11B DATASET v1.0 Category: Password management ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char username[50];
    char password[50];
    int login_attempts;
} User;

int main() {
    // Create a user struct
    User user1 = {"user1", "password1", 0};

    // Print the user details
    printf("Username: %s\n", user1.username);
    printf("Password: %s\n", user1.password);

    // Change the password
    strcpy(user1.password, "newpassword1");

    // Print the updated user details
    printf("Updated Username: %s\n", user1.username);
    printf("Updated Password: %s\n", user1.password);

    // Add another user
    User user2 = {"user2", "password2", 0};

    // Print the users
    printf("Users:\n");
    printf("User 1:\n");
    printf("Username: %s\n", user1.username);
    printf("Password: %s\n", user1.password);
    printf("Login Attempts: %d\n", user1.login_attempts);

    printf("\nUser 2:\n");
    printf("Username: %s\n", user2.username);
    printf("Password: %s\n", user2.password);
    printf("Login Attempts: %d\n", user2.login_attempts);

    // Increment login attempts
    user1.login_attempts++;
    user2.login_attempts++;

    // Print the updated users
    printf("\nUpdated Users:\n");
    printf("User 1:\n");
    printf("Username: %s\n", user1.username);
    printf("Password: %s\n", user1.password);
    printf("Login Attempts: %d\n", user1.login_attempts);

    printf("\nUser 2:\n");
    printf("Username: %s\n", user2.username);
    printf("Password: %s\n", user2.password);
    printf("Login Attempts: %d\n", user2.login_attempts);

    // Display the user with the most login attempts
    if (user1.login_attempts > user2.login_attempts) {
        printf("User with the most login attempts: User 1\n");
    } else if (user2.login_attempts > user1.login_attempts) {
        printf("User with the most login attempts: User 2\n");
    } else {
        printf("Both users have the same number of login attempts\n");
    }

    // Delete a user
    deleteUser(&user1);

    // Print the remaining users
    printf("\nRemaining Users:\n");
    printf("User 2:\n");
    printf("Username: %s\n", user2.username);
    printf("Password: %s\n", user2.password);
    printf("Login Attempts: %d\n", user2.login_attempts);

    return 0;
}

// Function to delete a user
void deleteUser(User* user) {
    free(user);
}