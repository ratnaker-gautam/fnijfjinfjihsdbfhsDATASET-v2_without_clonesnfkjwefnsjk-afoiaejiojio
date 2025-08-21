//GEMINI-pro DATASET v1.0 Category: Password management ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 256

// Password database
struct Password {
    char *name;
    char *password;
};

struct Password passwords[MAX_PASSWORDS];

// Utility functions
int get_random_number(int max) {
    return rand() % max;
}

char *get_random_string(int length) {
    char *str = malloc(length + 1);
    for (int i = 0; i < length; i++) {
        str[i] = get_random_number(26) + 'a';
    }
    str[length] = '\0';
    return str;
}

// Password management functions
int add_password(char *name, char *password) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].name == NULL) {
            passwords[i].name = strdup(name);
            passwords[i].password = strdup(password);
            return 1;
        }
    }
    return 0;
}

char *get_password(char *name) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(passwords[i].name, name) == 0) {
            return passwords[i].password;
        }
    }
    return NULL;
}

int delete_password(char *name) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(passwords[i].name, name) == 0) {
            free(passwords[i].name);
            free(passwords[i].password);
            passwords[i].name = NULL;
            passwords[i].password = NULL;
            return 1;
        }
    }
    return 0;
}

// Main function
int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Add some sample passwords
    add_password("facebook", "password123");
    add_password("google", "password456");
    add_password("amazon", "password789");

    // Get a random password
    char *random_password = get_random_string(10);

    // Add the random password to the database
    add_password("random", random_password);

    // Print the database
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].name != NULL) {
            printf("%s: %s\n", passwords[i].name, passwords[i].password);
        }
    }

    // Delete a password
    delete_password("random");

    // Print the database again
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].name != NULL) {
            printf("%s: %s\n", passwords[i].name, passwords[i].password);
        }
    }

    return 0;
}