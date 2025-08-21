//Gemma-7B DATASET v1.0 Category: Password management ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_PASSWORDS 10

typedef struct Password {
    char *name;
    char *password;
    int used;
} Password;

void manage_passwords(Password *passwords, int index) {
    printf("Enter password name: ");
    passwords[index].name = malloc(20);
    scanf("%s", passwords[index].name);

    printf("Enter password: ");
    passwords[index].password = malloc(20);
    scanf("%s", passwords[index].password);

    passwords[index].used = 0;
}

int main() {
    Password passwords[MAX_PASSWORDS];

    for (int i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].name = NULL;
        passwords[i].password = NULL;
        passwords[i].used = 0;
    }

    int index = 0;

    while (1) {
        printf("1. Create\n");
        printf("2. List\n");
        printf("3. Exit\n");

        int choice = 0;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                manage_passwords(passwords, index);
                index++;
                break;
            case 2:
                for (int i = 0; i < index; i++) {
                    if (passwords[i].used == 0) {
                        printf("Name: %s\n", passwords[i].name);
                        printf("Password: %s\n", passwords[i].password);
                    }
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
}