//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_USERS 10

typedef struct {
    int id;                 // User ID
    char name[MAX_NAME_LENGTH]; // User name
    int age;               // User age
} User;

void printUserDetails(User *user) {
    if (user != NULL) {
        printf("User ID: %d\n", user->id);
        printf("User Name: %s\n", user->name);
        printf("User Age: %d\n", user->age);
    } else {
        printf("User not found.\n");
    }
}

User *createUser(int id, const char *name, int age) {
    User *newUser = (User *)malloc(sizeof(User)); // Allocate memory for new user
    if (newUser == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return NULL; 
    }
    newUser->id = id;
    strncpy(newUser->name, name, MAX_NAME_LENGTH - 1);
    newUser->name[MAX_NAME_LENGTH - 1] = '\0'; // Ensure null termination
    newUser->age = age;
    
    return newUser;
}

void freeUser(User *user) {
    if (user != NULL) {
        free(user); // Free allocated memory
        user = NULL; // Avoid dangling pointer
    }
}

int main() {
    User **userList = (User **)malloc(sizeof(User *) * MAX_USERS); // Allocate memory for user list
    if (userList == NULL) {
        fprintf(stderr, "Memory allocation for user list failed!\n");
        return 1; 
    }

    // Initialize user list
    for (int i = 0; i < MAX_USERS; i++) {
        userList[i] = NULL; // Set all entries to NULL
    }

    // Adding Users
    for (int i = 0; i < MAX_USERS; i++) {
        char name[MAX_NAME_LENGTH];
        printf("Enter name for User %d: ", i + 1);
        fgets(name, MAX_NAME_LENGTH, stdin);

        // Remove newline character from fgets input
        size_t len = strlen(name);
        if (len > 0 && name[len - 1] == '\n') {
            name[len - 1] = '\0';
        }

        userList[i] = createUser(i + 1, name, 18 + i); // Create user with unique ID and age
        if (userList[i] == NULL) {
            fprintf(stderr, "Failed to create User %d.\n", i + 1);
            continue;
        }
    }

    // Display Users
    printf("\nUser List:\n");
    for (int i = 0; i < MAX_USERS; i++) {
        printUserDetails(userList[i]);
    }

    // Free Users
    for (int i = 0; i < MAX_USERS; i++) {
        freeUser(userList[i]); // Free each user
    }
    
    free(userList); // Free user list container

    return 0; 
}