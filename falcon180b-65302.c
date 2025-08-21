//Falcon-180B DATASET v1.0 Category: Password management ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_PASSWORDS 100
#define PASSWORD_LENGTH 32

typedef struct {
    char username[32];
    char password[PASSWORD_LENGTH];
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

bool find_password(char* username, char* password) {
    for (int i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            strcpy(password, passwords[i].password);
            return true;
        }
    }

    return false;
}

void print_passwords() {
    printf("Username\tPassword\n");
    for (int i = 0; i < num_passwords; i++) {
        printf("%s\t%s\n", passwords[i].username, passwords[i].password);
    }
}

int main() {
    char choice;
    while (true) {
        printf("Password Management System\n");
        printf("1. Add password\n");
        printf("2. Find password\n");
        printf("3. Print all passwords\n");
        printf("4. Exit\n");

        scanf("%c", &choice);

        switch (choice) {
            case '1':
                char username[32];
                char password[PASSWORD_LENGTH];
                printf("Enter username: ");
                scanf("%s", username);
                printf("Enter password: ");
                scanf("%s", password);
                add_password(username, password);
                break;

            case '2':
                char search_username[32];
                printf("Enter username to search: ");
                scanf("%s", search_username);

                char search_password[PASSWORD_LENGTH];
                if (find_password(search_username, search_password)) {
                    printf("Password found: %s\n", search_password);
                } else {
                    printf("Password not found.\n");
                }

                break;

            case '3':
                print_passwords();
                break;

            case '4':
                exit(0);

            default:
                printf("Invalid choice, try again.\n");
        }
    }

    return 0;
}