//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define NAME_LENGTH 50

typedef struct {
    int id;
    char name[NAME_LENGTH];
} User;

typedef struct {
    int userId;  // The ID of the user
    int index;   // Position in the user array
} UserIndex;

User users[MAX_USERS];
UserIndex userIndex[MAX_USERS];
int userCount = 0;
int indexCount = 0;

// Function declarations
void addUser(int id, const char *name);
void buildIndex();
int searchUserById(int id);
void displayUsers();

int main() {
    // Sample usage of the database
    addUser(101, "Alice");
    addUser(102, "Bob");
    addUser(103, "Charlie");
    addUser(104, "David");
    
    // Build the index after adding users
    buildIndex();

    // Display all users
    printf("User List:\n");
    displayUsers();

    // Searching for users by ID
    int searchId = 102;
    int foundIndex = searchUserById(searchId);
    if (foundIndex != -1) {
        printf("User found: ID: %d, Name: %s\n", users[foundIndex].id, users[foundIndex].name);
    } else {
        printf("User with ID %d not found.\n", searchId);
    }

    return 0;
}

void addUser(int id, const char *name) {
    if (userCount < MAX_USERS) {
        users[userCount].id = id;
        strncpy(users[userCount].name, name, NAME_LENGTH - 1);
        users[userCount].name[NAME_LENGTH - 1] = '\0'; // Ensuring null termination
        userCount++;
    } else {
        printf("User limit reached. Cannot add more users.\n");
    }
}

void buildIndex() {
    for (int i = 0; i < userCount; i++) {
        userIndex[i].userId = users[i].id;
        userIndex[i].index = i;
    }
    indexCount = userCount; // Save the number of indexed users
}

int searchUserById(int id) {
    for (int i = 0; i < indexCount; i++) {
        if (userIndex[i].userId == id) {
            return userIndex[i].index; // Return the index of the user in the database
        }
    }
    return -1; // User not found
}

void displayUsers() {
    for (int i = 0; i < userCount; i++) {
        printf("ID: %d, Name: %s\n", users[i].id, users[i].name);
    }
}