//Falcon-180B DATASET v1.0 Category: Password management ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 50

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    int length;
} password_t;

int main() {
    password_t passwords[MAX_PASSWORDS];
    int num_passwords = 0;

    char input[MAX_PASSWORD_LENGTH];
    while (1) {
        printf("Enter a password to add (or type 'exit' to quit): ");
        fgets(input, MAX_PASSWORD_LENGTH, stdin);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        int length = strlen(input);
        if (length <= 0 || length > MAX_PASSWORD_LENGTH) {
            printf("Invalid password length.\n");
            continue;
        }

        if (num_passwords >= MAX_PASSWORDS) {
            printf("Maximum number of passwords reached.\n");
            continue;
        }

        strcpy(passwords[num_passwords].password, input);
        passwords[num_passwords].length = length;
        num_passwords++;

        printf("Password added.\n");
    }

    printf("\nList of passwords:\n");
    for (int i = 0; i < num_passwords; i++) {
        printf("%d. ", i+1);
        for (int j = 0; j < passwords[i].length; j++) {
            printf("*");
        }
        printf("\n");
    }

    return 0;
}