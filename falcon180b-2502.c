//Falcon-180B DATASET v1.0 Category: Password management ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100

typedef struct {
    char *username;
    char *password;
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char *username, char *password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: Too many passwords.\n");
        return;
    }

    int i;
    for (i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            printf("Error: Username already exists.\n");
            return;
        }
    }

    passwords[num_passwords].username = strdup(username);
    passwords[num_passwords].password = strdup(password);
    num_passwords++;

    printf("Password added successfully.\n");
}

void delete_password(char *username) {
    int i;
    for (i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            free(passwords[i].username);
            free(passwords[i].password);

            int j;
            for (j = i; j < num_passwords - 1; j++) {
                passwords[j] = passwords[j + 1];
            }

            num_passwords--;

            printf("Password deleted successfully.\n");
            return;
        }
    }

    printf("Error: Username not found.\n");
}

void search_password(char *username) {
    int i;
    for (i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            printf("Password: %s\n", passwords[i].password);
            return;
        }
    }

    printf("Error: Username not found.\n");
}

int main() {
    add_password("example@example.com", "password123");
    add_password("test@example.com", "testpassword");

    search_password("example@example.com");

    delete_password("example@example.com");

    return 0;
}