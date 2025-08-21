//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: unmistakable
// Unique C Database Querying Example Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the database structure
typedef struct {
    int id;
    char name[32];
    char email[64];
} User;

// Define the database size
#define DB_SIZE 100

// Define the database
User database[DB_SIZE];

// Define the query function
void query(int id, char* name, char* email) {
    // Find the user with the given id
    for (int i = 0; i < DB_SIZE; i++) {
        if (database[i].id == id) {
            // Copy the name and email to the output parameters
            strcpy(name, database[i].name);
            strcpy(email, database[i].email);
            return;
        }
    }

    // If the user was not found, print an error message
    printf("User with id %d not found\n", id);
}

int main() {
    // Initialize the database
    for (int i = 0; i < DB_SIZE; i++) {
        database[i].id = i;
        sprintf(database[i].name, "User %d", i);
        sprintf(database[i].email, "user%d@example.com", i);
    }

    // Query the database
    char name[32];
    char email[64];
    query(1, name, email);
    printf("Name: %s\nEmail: %s\n", name, email);

    return 0;
}