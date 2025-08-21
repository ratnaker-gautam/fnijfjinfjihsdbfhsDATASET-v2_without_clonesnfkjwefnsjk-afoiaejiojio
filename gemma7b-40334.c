//Gemma-7B DATASET v1.0 Category: Password management ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASSWORDS 10

typedef struct Password {
    char name[20];
    char password[20];
    int used;
} Password;

int main() {
    Password passwords[MAX_PASSWORDS];
    int num_passwords = 0;

    for (int i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].used = 0;
    }

    while (1) {
        char action;
        printf("What would you like to do? (a) Add, (r) Remove, (u) Update, (l) List, (q) Quit: ");
        scanf(" %c", &action);

        switch (action) {
            case 'a':
                add_password(passwords, &num_passwords);
                break;
            case 'r':
                remove_password(passwords, &num_passwords);
                break;
            case 'u':
                update_password(passwords, &num_passwords);
                break;
            case 'l':
                list_passwords(passwords);
                break;
            case 'q':
                quit(passwords);
                break;
            default:
                printf("Invalid input. Please try again.\n");
        }
    }

    return 0;
}

void add_password(Password *passwords, int *num_passwords) {
    printf("Enter a name for the password: ");
    scanf(" %s", passwords[*num_passwords].name);

    printf("Enter a password: ");
    scanf(" %s", passwords[*num_passwords].password);

    passwords[*num_passwords].used = 1;
    (*num_passwords)++;
}

void remove_password(Password *passwords, int *num_passwords) {
    char name[20];

    printf("Enter the name of the password you want to remove: ");
    scanf(" %s", name);

    for (int i = 0; i < *num_passwords; i++) {
        if (strcmp(passwords[i].name, name) == 0) {
            passwords[i].used = 0;
            (*num_passwords)--;
            printf("Password removed.\n");
            return;
        }
    }

    printf("No password found with that name.\n");
}

void update_password(Password *passwords, int *num_passwords) {
    char name[20];

    printf("Enter the name of the password you want to update: ");
    scanf(" %s", name);

    for (int i = 0; i < *num_passwords; i++) {
        if (strcmp(passwords[i].name, name) == 0) {
            printf("Enter the new password: ");
            scanf(" %s", passwords[i].password);

            passwords[i].used = 1;
            printf("Password updated.\n");
            return;
        }
    }

    printf("No password found with that name.\n");
}

void list_passwords(Password *passwords) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].used) {
            printf("Name: %s, Password: %s\n", passwords[i].name, passwords[i].password);
        }
    }
}

void quit(Password *passwords) {
    printf("Goodbye! Thank you for using the password manager.\n");

    for (int i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].used = 0;
    }

    exit(0);
}