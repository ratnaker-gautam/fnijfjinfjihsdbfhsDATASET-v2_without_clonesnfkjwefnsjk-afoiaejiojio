//GEMINI-pro DATASET v1.0 Category: Password management ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 100

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    char website[MAX_PASSWORD_LENGTH];
} Password;

// Global array of passwords
Password passwords[MAX_PASSWORDS];

// Number of passwords stored
int num_passwords = 0;

// Function to add a new password
void add_password(char *password, char *website) {
    if (num_passwords == MAX_PASSWORDS) {
        printf("Error: Password array is full.\n");
        return;
    }

    strcpy(passwords[num_passwords].password, password);
    strcpy(passwords[num_passwords].website, website);
    num_passwords++;
}

// Function to find a password
char *find_password(char *website) {
    for (int i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].website, website) == 0) {
            return passwords[i].password;
        }
    }

    return NULL;
}

// Function to print all passwords
void print_passwords() {
    for (int i = 0; i < num_passwords; i++) {
        printf("%s: %s\n", passwords[i].website, passwords[i].password);
    }
}

int main() {
    // Add some sample passwords
    add_password("password1", "website1");
    add_password("password2", "website2");
    add_password("password3", "website3");

    // Find a password
    char *password = find_password("website2");
    if (password != NULL) {
        printf("Password for website2: %s\n", password);
    } else {
        printf("Password not found.\n");
    }

    // Print all passwords
    print_passwords();

    return 0;
}