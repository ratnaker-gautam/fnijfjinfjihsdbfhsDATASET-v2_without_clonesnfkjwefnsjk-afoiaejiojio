//Falcon-180B DATASET v1.0 Category: Password management ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 100

struct Password {
    char *username;
    char *password;
};

int main() {
    int numPasswords, i;
    char choice;
    struct Password passwords[MAX_PASSWORDS];

    //initialize passwords array
    for (i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].username = NULL;
        passwords[i].password = NULL;
    }

    do {
        printf("Password Manager\n");
        printf("=================\n");
        printf("1. Add a password\n");
        printf("2. Remove a password\n");
        printf("3. View all passwords\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
            case '1':
                printf("Enter the username: ");
                char *username = (char *)malloc(100 * sizeof(char));
                scanf("%s", username);
                printf("Enter the password: ");
                char *password = (char *)malloc(100 * sizeof(char));
                scanf("%s", password);
                int j;
                for (j = 0; j < numPasswords; j++) {
                    if (passwords[j].username == NULL) {
                        passwords[j].username = username;
                        passwords[j].password = password;
                        break;
                    }
                }
                if (j == numPasswords) {
                    printf("Maximum number of passwords reached.\n");
                }
                break;
            case '2':
                printf("Enter the username: ");
                char *removeUsername = (char *)malloc(100 * sizeof(char));
                scanf("%s", removeUsername);
                int k;
                for (k = 0; k < numPasswords; k++) {
                    if (strcmp(passwords[k].username, removeUsername) == 0) {
                        free(passwords[k].username);
                        free(passwords[k].password);
                        passwords[k].username = NULL;
                        passwords[k].password = NULL;
                        break;
                    }
                }
                if (k == numPasswords) {
                    printf("Username not found.\n");
                }
                break;
            case '3':
                printf("Username\t\tPassword\n");
                for (i = 0; i < numPasswords; i++) {
                    if (passwords[i].username!= NULL) {
                        printf("%s\t\t%s\n", passwords[i].username, passwords[i].password);
                    }
                }
                break;
            case '4':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (choice!= '4');

    return 0;
}