//Falcon-180B DATASET v1.0 Category: Password management ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 100

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    int length;
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void generate_password(Password *password) {
    const char chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    int length = rand() % 15 + 8; // Generate a random length between 8 and 22 characters
    password->length = length;
    for (int i = 0; i < length; i++) {
        password->password[i] = chars[rand() % strlen(chars)];
    }
    password->password[length] = '\0';
}

int main() {
    setbuf(stdout, NULL);
    setbuf(stdin, NULL);
    setbuf(stderr, NULL);

    srand(time(NULL));

    while (1) {
        printf("Enter a command:\n");
        char command[MAX_PASSWORD_LENGTH];
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0';

        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strcmp(command, "generate") == 0) {
            Password password;
            generate_password(&password);
            printf("Generated password: %s\n", password.password);
        } else if (strcmp(command, "store") == 0) {
            char password[MAX_PASSWORD_LENGTH];
            printf("Enter password to store:\n");
            fgets(password, sizeof(password), stdin);
            password[strcspn(password, "\n")] = '\0';

            Password p;
            strcpy(p.password, password);
            p.length = strlen(password);

            if (num_passwords >= MAX_PASSWORDS) {
                printf("Maximum number of passwords reached.\n");
            } else {
                passwords[num_passwords++] = p;
                printf("Password stored.\n");
            }
        } else if (strcmp(command, "retrieve") == 0) {
            int index;
            printf("Enter password index to retrieve (0-%d):\n", num_passwords - 1);
            scanf("%d", &index);

            if (index >= 0 && index < num_passwords) {
                printf("Password: %s\n", passwords[index].password);
            } else {
                printf("Invalid password index.\n");
            }
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}