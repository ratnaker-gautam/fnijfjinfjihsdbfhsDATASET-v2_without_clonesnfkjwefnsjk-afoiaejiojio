//Gemma-7B DATASET v1.0 Category: Password management ; Style: cheerful
#include <stdio.h>
#include <string.h>

#define MAX_PASSWORDS 10

typedef struct Password {
    char name[25];
    char password[100];
    int used;
} Password;

int main() {
    Password passwords[MAX_PASSWORDS];
    int i = 0;

    for (i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].used = 0;
    }

    printf("Welcome to the Jolly Password Manager!\n");
    printf("Please choose an option:\n");
    printf("1. Create a new password\n");
    printf("2. View your passwords\n");
    printf("3. Update a password\n");
    printf("4. Delete a password\n");

    int choice = 0;
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            createPassword(passwords);
            break;
        case 2:
            viewPasswords(passwords);
            break;
        case 3:
            updatePassword(passwords);
            break;
        case 4:
            deletePassword(passwords);
            break;
        default:
            printf("Invalid choice.\n");
    }

    return 0;
}

void createPassword(Password *passwords) {
    printf("Please enter a name for your password:** ");
    scanf("%s", passwords->name);

    printf("Please enter a strong password:** ");
    scanf("%s", passwords->password);

    passwords->used = 1;
}

void viewPasswords(Password *passwords) {
    int i = 0;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].used) {
            printf("%s's password is: %s\n", passwords[i].name, passwords[i].password);
        }
    }
}

void updatePassword(Password *passwords) {
    printf("Please enter the name of the password you want to update:");
    scanf("%s", passwords->name);

    printf("Please enter the new password:");
    scanf("%s", passwords->password);

    passwords->used = 1;
}

void deletePassword(Password *passwords) {
    printf("Please enter the name of the password you want to delete:");
    scanf("%s", passwords->name);

    int i = 0;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(passwords[i].name, passwords->name) == 0) {
            passwords[i].used = 0;
        }
    }
}