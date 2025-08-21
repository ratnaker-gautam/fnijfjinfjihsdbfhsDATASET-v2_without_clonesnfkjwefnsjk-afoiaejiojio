//Falcon-180B DATASET v1.0 Category: Password management ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USER 20
#define MAX_PASSWORD 20
#define MAX_SALT 20

struct User {
    char name[MAX_USER];
    char password[MAX_PASSWORD];
    char salt[MAX_SALT];
};

void generateRandomString(char *str, int length) {
    const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    for (int i = 0; i < length; i++) {
        str[i] = charset[rand() % strlen(charset)];
    }
    str[length - 1] = '\0';
}

void hashPassword(char *password, char *salt, char *hashedPassword) {
    int i = 0;
    for (i = 0; i < strlen(password); i++) {
        hashedPassword[i] = password[i] ^ salt[i];
    }
    for (; i < strlen(salt); i++) {
        hashedPassword[i] = salt[i];
    }
    hashedPassword[strlen(salt)] = '\0';
}

int main() {
    int numUsers;
    printf("Enter the number of users: ");
    scanf("%d", &numUsers);

    struct User users[numUsers];

    for (int i = 0; i < numUsers; i++) {
        printf("Enter the name of user %d: ", i + 1);
        scanf("%s", users[i].name);

        printf("Enter the password for user %s: ", users[i].name);
        scanf("%s", users[i].password);

        generateRandomString(users[i].salt, strlen(users[i].password));

        hashPassword(users[i].password, users[i].salt, users[i].password);
    }

    char username[MAX_USER];
    char password[MAX_PASSWORD];

    while (1) {
        printf("Enter your username: ");
        scanf("%s", username);

        int found = 0;
        for (int i = 0; i < numUsers; i++) {
            if (strcmp(users[i].name, username) == 0) {
                printf("Enter your password: ");
                scanf("%s", password);

                if (strcmp(users[i].password, password) == 0) {
                    printf("Login successful!\n");
                    found = 1;
                    break;
                }
            }
        }

        if (!found) {
            printf("Invalid username or password.\n");
        }
    }

    return 0;
}