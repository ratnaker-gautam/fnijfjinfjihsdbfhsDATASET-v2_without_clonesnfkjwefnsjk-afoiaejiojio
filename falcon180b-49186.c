//Falcon-180B DATASET v1.0 Category: Password management ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 64

typedef struct {
    char *username;
    char *password;
} password_t;

password_t passwords[MAX_PASSWORDS];
int num_passwords = 0;

void menu() {
    printf("\n");
    printf("Password Manager - Cyberpunk Edition\n");
    printf("=====================================\n");
    printf("1. Add a new password\n");
    printf("2. View a password\n");
    printf("3. Delete a password\n");
    printf("4. Exit\n");
    printf("\n");
}

int main() {
    setbuf(stdout, NULL);
    setbuf(stdin, NULL);
    setbuf(stderr, NULL);

    while (true) {
        menu();

        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            add_password();
            break;
        case 2:
            view_password();
            break;
        case 3:
            delete_password();
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}

void add_password() {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Maximum number of passwords reached.\n");
        return;
    }

    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter username: ");
    scanf("%s", username);

    printf("Enter password: ");
    scanf("%s", password);

    passwords[num_passwords].username = strdup(username);
    passwords[num_passwords].password = strdup(password);

    num_passwords++;

    printf("Password added successfully.\n");
}

void view_password() {
    int index;

    printf("Enter index of password to view: ");
    scanf("%d", &index);

    if (index >= 0 && index < num_passwords) {
        printf("Username: %s\n", passwords[index].username);
        printf("Password: %s\n", passwords[index].password);
    } else {
        printf("Invalid index.\n");
    }
}

void delete_password() {
    int index;

    printf("Enter index of password to delete: ");
    scanf("%d", &index);

    if (index >= 0 && index < num_passwords) {
        free(passwords[index].username);
        free(passwords[index].password);

        for (int i = index; i < num_passwords - 1; i++) {
            passwords[i] = passwords[i + 1];
        }

        num_passwords--;

        printf("Password deleted successfully.\n");
    } else {
        printf("Invalid index.\n");
    }
}