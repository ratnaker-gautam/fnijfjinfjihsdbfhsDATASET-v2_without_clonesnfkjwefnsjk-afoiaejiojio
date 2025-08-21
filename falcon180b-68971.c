//Falcon-180B DATASET v1.0 Category: Password management ; Style: Claude Shannon
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PASSWORDS 100
#define PASSWORD_LENGTH 16

typedef struct {
    char password[PASSWORD_LENGTH];
    time_t last_modified;
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void generate_password(char *password) {
    const char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()_+-=[]{}\\|;':\",.<>/? ";
    int password_length = strlen(charset) - 1;
    int i;

    for (i = 0; i < PASSWORD_LENGTH; i++) {
        password[i] = charset[rand() % password_length];
    }

    password[PASSWORD_LENGTH - 1] = '\0';
}

int find_password(char *password) {
    int i;

    for (i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].password, password) == 0) {
            return i;
        }
    }

    return -1;
}

void add_password(char *password) {
    int index = find_password(password);

    if (index == -1) {
        if (num_passwords >= MAX_PASSWORDS) {
            printf("Error: Too many passwords.\n");
            return;
        }

        generate_password(passwords[num_passwords].password);
        strcpy(password, passwords[num_passwords].password);
        passwords[num_passwords].last_modified = time(NULL);
        num_passwords++;
    } else {
        passwords[index].last_modified = time(NULL);
    }

    printf("Password added or updated.\n");
}

void list_passwords() {
    int i;

    for (i = 0; i < num_passwords; i++) {
        printf("%s (%ld)\n", passwords[i].password, passwords[i].last_modified);
    }
}

int main() {
    srand(time(NULL));

    while (1) {
        printf("1. Add password\n");
        printf("2. List passwords\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char password[PASSWORD_LENGTH];
            printf("Enter password: ");
            scanf("%s", password);
            add_password(password);
            break;

        case 2:
            list_passwords();
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}