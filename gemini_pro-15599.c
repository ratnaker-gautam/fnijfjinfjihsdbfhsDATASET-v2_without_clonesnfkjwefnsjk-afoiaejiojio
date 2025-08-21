//GEMINI-pro DATASET v1.0 Category: Password management ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store a password entry
typedef struct password_entry {
    char website[50];
    char username[50];
    char password[50];
} password_entry;

// Global array to store the password entries
password_entry passwords[100];

// Index of the next available entry in the array
int next_index = 0;

// Function to add a new password entry
void add_password(char *website, char *username, char *password) {
    // Check if the array is full
    if (next_index == 100) {
        printf("Error: Password array is full.\n");
        return;
    }

    // Copy the data into the next available entry
    strcpy(passwords[next_index].website, website);
    strcpy(passwords[next_index].username, username);
    strcpy(passwords[next_index].password, password);

    // Increment the index of the next available entry
    next_index++;
}

// Function to search for a password entry by website
password_entry *search_password(char *website) {
    // Loop through the array to find the entry
    for (int i = 0; i < next_index; i++) {
        if (strcmp(passwords[i].website, website) == 0) {
            // Return a pointer to the entry
            return &passwords[i];
        }
    }

    // If the entry is not found, return NULL
    return NULL;
}

// Function to delete a password entry by website
void delete_password(char *website) {
    // Loop through the array to find the entry
    for (int i = 0; i < next_index; i++) {
        if (strcmp(passwords[i].website, website) == 0) {
            // Shift the remaining entries down to fill the gap
            for (int j = i + 1; j < next_index; j++) {
                passwords[j - 1] = passwords[j];
            }

            // Decrement the index of the next available entry
            next_index--;

            return;
        }
    }

    // If the entry is not found, do nothing
}

// Function to print all password entries
void print_passwords() {
    // Loop through the array and print each entry
    for (int i = 0; i < next_index; i++) {
        printf("%s %s %s\n", passwords[i].website, passwords[i].username, passwords[i].password);
    }
}

// Main function
int main() {
    // Add some sample password entries
    add_password("google.com", "john.doe", "password123");
    add_password("amazon.com", "jane.doe", "password456");
    add_password("facebook.com", "mark.zuckerberg", "password789");

    // Search for a password entry by website
    password_entry *entry = search_password("amazon.com");
    if (entry != NULL) {
        printf("Found password entry for %s: %s %s\n", entry->website, entry->username, entry->password);
    } else {
        printf("Password entry not found.\n");
    }

    // Delete a password entry by website
    delete_password("facebook.com");

    // Print all password entries
    print_passwords();

    return 0;
}