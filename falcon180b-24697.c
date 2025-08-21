//Falcon-180B DATASET v1.0 Category: Password management ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100

// Password structure
typedef struct {
    char username[50];
    char password[50];
} password_t;

password_t passwords[MAX_PASSWORDS];

int main() {
    int i, n;

    // Initialize passwords
    for (i = 0; i < MAX_PASSWORDS; i++) {
        strcpy(passwords[i].username, "");
        strcpy(passwords[i].password, "");
    }

    while (1) {
        printf("\nPassword Manager\n");
        printf("1. Add password\n");
        printf("2. Remove password\n");
        printf("3. List passwords\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &n);

        switch (n) {
        case 1:
            add_password();
            break;
        case 2:
            remove_password();
            break;
        case 3:
            list_passwords();
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice!\n");
        }
    }

    return 0;
}

// Add password
void add_password() {
    int i, j;
    char username[50], password[50];

    printf("Enter username: ");
    scanf("%s", username);

    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (strlen(passwords[i].username) == 0) {
            strcpy(passwords[i].username, username);
            break;
        }
    }

    if (i == MAX_PASSWORDS) {
        printf("Maximum passwords reached!\n");
        return;
    }

    printf("Enter password: ");
    scanf("%s", password);

    strcpy(passwords[i].password, password);

    printf("Password added successfully!\n");
}

// Remove password
void remove_password() {
    char username[50];

    printf("Enter username: ");
    scanf("%s", username);

    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            strcpy(passwords[i].username, "");
            strcpy(passwords[i].password, "");
            printf("Password removed successfully!\n");
            return;
        }
    }

    printf("Password not found!\n");
}

// List passwords
void list_passwords() {
    int i;

    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (strlen(passwords[i].username)!= 0) {
            printf("Username: %s\nPassword: %s\n", passwords[i].username, passwords[i].password);
        }
    }
}