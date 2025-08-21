//Falcon-180B DATASET v1.0 Category: Password management ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 100

typedef struct {
    char username[50];
    char password[100];
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

int main() {
    char choice;
    while (1) {
        printf("Enter your choice:\n");
        printf("1. Add password\n");
        printf("2. Remove password\n");
        printf("3. View all passwords\n");
        printf("4. Exit\n");
        scanf("%c", &choice);
        switch (choice) {
            case '1':
                add_password();
                break;
            case '2':
                remove_password();
                break;
            case '3':
                view_passwords();
                break;
            case '4':
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}

void add_password() {
    printf("Enter username: ");
    scanf("%s", passwords[num_passwords].username);
    printf("Enter password: ");
    scanf("%s", passwords[num_passwords].password);
    num_passwords++;
}

void remove_password() {
    printf("Enter username: ");
    char username[50];
    scanf("%s", username);
    for (int i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            for (int j = i; j < num_passwords - 1; j++) {
                strcpy(passwords[j].username, passwords[j+1].username);
                strcpy(passwords[j].password, passwords[j+1].password);
            }
            num_passwords--;
            break;
        }
    }
}

void view_passwords() {
    for (int i = 0; i < num_passwords; i++) {
        printf("%s:%s\n", passwords[i].username, passwords[i].password);
    }
}