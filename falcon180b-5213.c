//Falcon-180B DATASET v1.0 Category: System administration ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_USERS 100
#define MAX_PASSWORDS 100
#define MAX_LOGINS 1000

typedef struct {
    char username[20];
    char password[20];
    int logins;
} User;

User users[MAX_USERS];
int num_users = 0;
int num_logins = 0;

void init_users() {
    for (int i = 0; i < MAX_USERS; i++) {
        users[i].logins = 0;
    }
}

void add_user(char* username, char* password) {
    for (int i = 0; i < num_users; i++) {
        if (strcmp(users[i].username, username) == 0) {
            printf("User already exists.\n");
            return;
        }
    }
    strcpy(users[num_users].username, username);
    strcpy(users[num_users].password, password);
    num_users++;
    printf("User added.\n");
}

int login(char* username, char* password) {
    for (int i = 0; i < num_users; i++) {
        if (strcmp(users[i].username, username) == 0 && strcmp(users[i].password, password) == 0) {
            users[i].logins++;
            num_logins++;
            printf("Login successful.\n");
            return 1;
        }
    }
    printf("Login failed.\n");
    return 0;
}

void print_statistics() {
    printf("Total users: %d\n", num_users);
    printf("Total logins: %d\n", num_logins);
}

int main() {
    srand(time(NULL));
    init_users();

    while (1) {
        int choice;
        printf("1. Add user\n2. Login\n3. Print statistics\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char username[21], password[21];
            printf("Enter username: ");
            scanf("%s", username);
            printf("Enter password: ");
            scanf("%s", password);
            add_user(username, password);
            break;
        case 2:
            char uname[21], pass[21];
            printf("Enter username: ");
            scanf("%s", uname);
            printf("Enter password: ");
            scanf("%s", pass);
            if (login(uname, pass)) {
                printf("User %s logged in.\n", uname);
            }
            break;
        case 3:
            print_statistics();
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}