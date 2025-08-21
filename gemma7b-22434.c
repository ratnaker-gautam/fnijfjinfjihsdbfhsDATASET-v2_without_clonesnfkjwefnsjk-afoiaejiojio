//Gemma-7B DATASET v1.0 Category: Password management ; Style: excited
#include <stdio.h>
#include <string.h>

#define MAX_PASSWORDS 10

typedef struct Password {
    char name[20];
    char password[20];
    int used;
} Password;

int main() {
    Password passwords[MAX_PASSWORDS];
    int i, j, k, flag = 0;

    for (i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].used = 0;
    }

    printf("Welcome to the Crazy Password Manager!\n");
    printf("Please create a new password or select an existing one:\n");

    // Get the password
    scanf("%s", passwords[0].name);

    // Set the password
    scanf("%s", passwords[0].password);

    passwords[0].used = 1;

    for (i = 1; i < MAX_PASSWORDS; i++) {
        printf("Do you want to create a new password or select an existing one? (New/Existing): ");
        scanf("%s", &j);

        if (j == "New") {
            printf("Please create a new password: ");
            scanf("%s", passwords[i].name);
            printf("Please set your password: ");
            scanf("%s", passwords[i].password);
            passwords[i].used = 1;
        } else if (j == "Existing") {
            printf("Please enter the name of your existing password: ");
            scanf("%s", passwords[i].name);

            for (k = 0; k < MAX_PASSWORDS; k++) {
                if (strcmp(passwords[k].name, passwords[i].name) == 0 && passwords[k].used == 1) {
                    printf("Your password is: %s\n", passwords[k].password);
                    flag = 1;
                    break;
                }
            }

            if (flag == 0) {
                printf("Password not found.\n");
            }
        } else {
            printf("Invalid input.\n");
        }
    }

    return 0;
}