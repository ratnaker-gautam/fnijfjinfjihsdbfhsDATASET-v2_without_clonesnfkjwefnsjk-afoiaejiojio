//GEMINI-pro DATASET v1.0 Category: Password management ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a password
#define MAX_PW_LEN 256

// Define the number of passwords to store
#define NUM_PWS 10

// Define the structure of a password entry
typedef struct {
    char username[MAX_PW_LEN];
    char password[MAX_PW_LEN];
} password_entry;

// Define the array of password entries
password_entry passwords[NUM_PWS];

// Prompt the user for a username and password
void get_credentials(char *username, char *password) {
    printf("Enter your username: ");
    scanf("%s", username);
    printf("Enter your password: ");
    scanf("%s", password);
}

// Add a new password entry to the array
void add_password(char *username, char *password) {
    // Find an empty slot in the array
    int i;
    for (i = 0; i < NUM_PWS; i++) {
        if (passwords[i].username[0] == '\0') {
            break;
        }
    }

    // If there is no empty slot, print an error message
    if (i == NUM_PWS) {
        printf("Error: Password array is full\n");
        return;
    }

    // Copy the username and password into the array
    strcpy(passwords[i].username, username);
    strcpy(passwords[i].password, password);
}

// Search for a password entry in the array
int find_password(char *username) {
    // Iterate through the array
    int i;
    for (i = 0; i < NUM_PWS; i++) {
        // If the username matches, return the index of the entry
        if (strcmp(passwords[i].username, username) == 0) {
            return i;
        }
    }

    // If the username is not found, return -1
    return -1;
}

// Print the password entry for a given username
void print_password(char *username) {
    // Find the index of the entry
    int index = find_password(username);

    // If the entry is not found, print an error message
    if (index == -1) {
        printf("Error: Password not found\n");
        return;
    }

    // Print the username and password
    printf("Username: %s\n", passwords[index].username);
    printf("Password: %s\n", passwords[index].password);
}

// Delete a password entry from the array
void delete_password(char *username) {
    // Find the index of the entry
    int index = find_password(username);

    // If the entry is not found, print an error message
    if (index == -1) {
        printf("Error: Password not found\n");
        return;
    }

    // Clear the username and password fields
    memset(passwords[index].username, 0, MAX_PW_LEN);
    memset(passwords[index].password, 0, MAX_PW_LEN);
}

// Print the menu
void print_menu() {
    printf("\nPassword Manager\n");
    printf("-----------------\n");
    printf("1. Add a password\n");
    printf("2. Find a password\n");
    printf("3. Print a password\n");
    printf("4. Delete a password\n");
    printf("5. Quit\n");
    printf("Enter your choice: ");
}

// Main function
int main() {
    // Initialize the password array
    memset(passwords, 0, sizeof(passwords));

    // Print the menu
    print_menu();

    // Get the user's choice
    int choice;
    scanf("%d", &choice);

    // Handle the user's choice
    while (choice != 5) {
        switch (choice) {
            case 1:
                // Get the username and password
                char username[MAX_PW_LEN];
                char password[MAX_PW_LEN];
                get_credentials(username, password);

                // Add the password to the array
                add_password(username, password);

                break;
            case 2:
                // Get the username
                char username2[MAX_PW_LEN];
                printf("Enter the username: ");
                scanf("%s", username2);

                // Find the password
                int index = find_password(username2);

                // If the password is not found, print an error message
                if (index == -1) {
                    printf("Error: Password not found\n");
                } else {
                    // Print the password
                    printf("Password: %s\n", passwords[index].password);
                }

                break;
            case 3:
                // Get the username
                char username3[MAX_PW_LEN];
                printf("Enter the username: ");
                scanf("%s", username3);

                // Print the password
                print_password(username3);

                break;
            case 4:
                // Get the username
                char username4[MAX_PW_LEN];
                printf("Enter the username: ");
                scanf("%s", username4);

                // Delete the password
                delete_password(username4);

                break;
            default:
                printf("Error: Invalid choice\n");
        }

        // Print the menu
        print_menu();

        // Get the user's choice
        scanf("%d", &choice);
    }

    return 0;
}