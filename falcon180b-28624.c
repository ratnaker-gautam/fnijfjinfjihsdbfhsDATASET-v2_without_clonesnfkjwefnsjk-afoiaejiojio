//Falcon-180B DATASET v1.0 Category: Password management ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 10
#define MAX_PASSWORD_LENGTH 100

typedef struct {
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} password_t;

password_t passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char* username, char* password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }

    strcpy(passwords[num_passwords].username, username);
    strcpy(passwords[num_passwords].password, password);
    num_passwords++;
}

void remove_password(int index) {
    if (index < 0 || index >= num_passwords) {
        printf("Error: Invalid password index.\n");
        return;
    }

    for (int i = index; i < num_passwords - 1; i++) {
        strcpy(passwords[i].username, passwords[i+1].username);
        strcpy(passwords[i].password, passwords[i+1].password);
    }

    num_passwords--;
}

void display_passwords() {
    printf("Passwords:\n");
    for (int i = 0; i < num_passwords; i++) {
        printf("%s - %s\n", passwords[i].username, passwords[i].password);
    }
}

int main() {
    char choice;
    while (1) {
        printf("Password Manager\n");
        printf("A - Add password\n");
        printf("R - Remove password\n");
        printf("D - Display passwords\n");
        printf("Q - Quit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
            case 'A':
                char username[MAX_PASSWORD_LENGTH], password[MAX_PASSWORD_LENGTH];
                printf("Enter username: ");
                scanf("%s", username);
                printf("Enter password: ");
                scanf("%s", password);
                add_password(username, password);
                break;
            case 'R':
                int index;
                printf("Enter password index to remove: ");
                scanf("%d", &index);
                remove_password(index);
                break;
            case 'D':
                display_passwords();
                break;
            case 'Q':
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}