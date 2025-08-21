//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: excited
// Database Simulation Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for the database
typedef struct {
    char name[50];
    int age;
    char email[100];
    char phone[10];
} User;

// Function to insert a new user into the database
void insert_user(User* database, int num_users, char* name, int age, char* email, char* phone) {
    // Check if the database is full
    if (num_users == 10) {
        printf("Database is full\n");
        return;
    }

    // Insert the new user
    strcpy(database[num_users].name, name);
    database[num_users].age = age;
    strcpy(database[num_users].email, email);
    strcpy(database[num_users].phone, phone);

    // Increment the number of users
    num_users++;
}

// Function to search for a user in the database
int search_user(User* database, int num_users, char* name) {
    // Search for the user in the database
    for (int i = 0; i < num_users; i++) {
        if (strcmp(database[i].name, name) == 0) {
            return i;
        }
    }

    // If the user is not found, return -1
    return -1;
}

// Function to delete a user from the database
void delete_user(User* database, int num_users, char* name) {
    // Find the user in the database
    int index = search_user(database, num_users, name);

    // If the user is not found, return
    if (index == -1) {
        return;
    }

    // Delete the user by overwriting it with the last user in the database
    database[index] = database[num_users - 1];

    // Decrement the number of users
    num_users--;
}

// Function to print the database
void print_database(User* database, int num_users) {
    // Print the database
    for (int i = 0; i < num_users; i++) {
        printf("%s, %d, %s, %s\n", database[i].name, database[i].age, database[i].email, database[i].phone);
    }
}

int main() {
    // Initialize the database
    User database[10];
    int num_users = 0;

    // Add some users to the database
    insert_user(database, num_users, "John", 25, "john@example.com", "1234567890");
    insert_user(database, num_users, "Jane", 30, "jane@example.com", "0987654321");
    insert_user(database, num_users, "Bob", 40, "bob@example.com", "1111111111");

    // Search for a user in the database
    int index = search_user(database, num_users, "John");
    if (index != -1) {
        printf("Found user at index %d\n", index);
    } else {
        printf("User not found\n");
    }

    // Delete a user from the database
    delete_user(database, num_users, "Jane");

    // Print the database
    print_database(database, num_users);

    return 0;
}