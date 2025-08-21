//Falcon-180B DATASET v1.0 Category: Password management ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 10 // Maximum number of passwords that can be stored

typedef struct {
    char username[20];
    char password[50];
} Password;

Password passwords[MAX_PASSWORDS]; // Array of passwords
int num_passwords = 0; // Number of passwords currently stored

void add_password() {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Sorry, you can't add any more passwords.\n");
        return;
    }

    printf("Enter username: ");
    scanf("%s", passwords[num_passwords].username);

    printf("Enter password: ");
    scanf("%s", passwords[num_passwords].password);

    num_passwords++;
    printf("Password added successfully.\n");
}

void view_passwords() {
    if (num_passwords == 0) {
        printf("No passwords stored.\n");
        return;
    }

    printf("Passwords:\n");
    for (int i = 0; i < num_passwords; i++) {
        printf("%s - %s\n", passwords[i].username, passwords[i].password);
    }
}

void search_password(char *username) {
    int found = 0;

    for (int i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            printf("Password for %s: %s\n", username, passwords[i].password);
            found = 1;
            break;
        }
    }

    if (found == 0) {
        printf("Password not found.\n");
    }
}

int main() {
    int choice;

    do {
        printf("1. Add password\n");
        printf("2. View passwords\n");
        printf("3. Search password\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            add_password();
            break;
        case 2:
            view_passwords();
            break;
        case 3:
            char username[20];
            printf("Enter username to search: ");
            scanf("%s", username);
            search_password(username);
            break;
        case 4:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}