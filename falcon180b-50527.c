//Falcon-180B DATASET v1.0 Category: Password management ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100

typedef struct {
    char website[50];
    char username[50];
    char password[100];
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password() {
    char website[50], username[50], password[100];

    printf("Enter website: ");
    scanf("%s", website);

    printf("Enter username: ");
    scanf("%s", username);

    printf("Enter password: ");
    scanf("%s", password);

    strcpy(passwords[num_passwords].website, website);
    strcpy(passwords[num_passwords].username, username);
    strcpy(passwords[num_passwords].password, password);

    num_passwords++;
}

void view_passwords() {
    int i;

    for (i = 0; i < num_passwords; i++) {
        printf("Website: %s\nUsername: %s\nPassword: %s\n\n", passwords[i].website, passwords[i].username, passwords[i].password);
    }
}

void search_password(char *website) {
    int i;

    for (i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].website, website) == 0) {
            printf("Website: %s\nUsername: %s\nPassword: %s\n\n", passwords[i].website, passwords[i].username, passwords[i].password);
        }
    }
}

int main() {
    int choice;

    do {
        printf("\nPassword Manager\n");
        printf("1. Add password\n2. View passwords\n3. Search password\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_password();
                break;
            case 2:
                view_passwords();
                break;
            case 3:
                char website[50];
                printf("Enter website: ");
                scanf("%s", website);
                search_password(website);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= 4);

    return 0;
}