//Falcon-180B DATASET v1.0 Category: Password management ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 100

typedef struct {
    char username[100];
    char password[100];
    int length;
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
    passwords[num_passwords].length = strlen(password);

    num_passwords++;
}

void print_passwords() {
    printf("Username\tPassword\tLength\n");
    for (int i = 0; i < num_passwords; i++) {
        printf("%s\t%s\t%d\n", passwords[i].username, passwords[i].password, passwords[i].length);
    }
}

void delete_password(char* username) {
    for (int i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            strcpy(passwords[i].username, "");
            strcpy(passwords[i].password, "");
            passwords[i].length = 0;

            printf("Password deleted for %s.\n", username);

            return;
        }
    }

    printf("Password not found for %s.\n", username);
}

void main() {
    char choice;
    do {
        printf("1. Add password\n2. Print passwords\n3. Delete password\n4. Exit\n");
        scanf("%c", &choice);

        switch(choice) {
            case '1':
                char username[100], password[100];
                printf("Enter username: ");
                scanf("%s", username);
                printf("Enter password: ");
                scanf("%s", password);
                add_password(username, password);
                break;

            case '2':
                print_passwords();
                break;

            case '3':
                char del_username[100];
                printf("Enter username to delete password: ");
                scanf("%s", del_username);
                delete_password(del_username);
                break;

            case '4':
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice.\n");
        }
    } while(choice!= '4');
}