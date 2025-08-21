//Falcon-180B DATASET v1.0 Category: Password management ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USER 10
#define MAX_PASSWORD_SIZE 20
#define MAX_PASSWORD_LENGTH 8

typedef struct {
    char username[MAX_USER];
    char password[MAX_PASSWORD_SIZE];
    int length;
} user_t;

void main() {
    int choice, i;
    user_t users[MAX_USER];
    char input[MAX_USER];

    for (i = 0; i < MAX_USER; i++) {
        strcpy(users[i].username, " ");
        strcpy(users[i].password, " ");
        users[i].length = 0;
    }

    do {
        printf("\nROMEO AND JULIET PASSWORD MANAGER\n");
        printf("1. Create user\n2. Login\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter username: ");
                scanf("%s", input);

                for (i = 0; i < MAX_USER; i++) {
                    if (strcmp(input, users[i].username) == 0) {
                        printf("User already exists.\n");
                        break;
                    }
                }

                if (i == MAX_USER) {
                    printf("User created successfully.\n");
                    strcpy(users[i].username, input);
                    strcpy(users[i].password, " ");
                    users[i].length = 0;
                }

                break;

            case 2:
                printf("Enter username: ");
                scanf("%s", input);

                for (i = 0; i < MAX_USER; i++) {
                    if (strcmp(input, users[i].username) == 0) {
                        printf("Enter password: ");
                        scanf("%s", users[i].password);

                        if (strcmp(users[i].password, " ")!= 0) {
                            if (strcmp(users[i].password, input) == 0) {
                                printf("Login successful.\n");
                            } else {
                                printf("Incorrect password.\n");
                            }
                        } else {
                            printf("Password not set.\n");
                        }

                        break;
                    }
                }

                if (i == MAX_USER) {
                    printf("User not found.\n");
                }

                break;

            case 3:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);
}