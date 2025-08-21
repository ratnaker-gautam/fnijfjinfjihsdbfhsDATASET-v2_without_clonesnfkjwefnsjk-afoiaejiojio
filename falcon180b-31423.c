//Falcon-180B DATASET v1.0 Category: Password management ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 1000
#define MAX_PASSWORD_LENGTH 50

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    int length;
} Password;

Password *passwords = NULL;
int num_passwords = 0;

void init() {
    passwords = (Password *)malloc(MAX_PASSWORDS * sizeof(Password));
    if (passwords == NULL) {
        printf("Error: Failed to allocate memory for passwords.\n");
        exit(1);
    }
    num_passwords = 0;
}

void add_password(char *password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }
    passwords[num_passwords].length = strlen(password);
    strcpy(passwords[num_passwords].password, password);
    num_passwords++;
}

void generate_password(int length) {
    char password[MAX_PASSWORD_LENGTH];
    int i;
    for (i = 0; i < length; i++) {
        password[i] = 'a' + rand() % 26;
    }
    password[length] = '\0';
    add_password(password);
    printf("Generated password: %s\n", password);
}

int main() {
    init();
    int choice;
    while (1) {
        printf("\nPassword Management System\n");
        printf("1. Add Password\n");
        printf("2. Generate Password\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            char password[MAX_PASSWORD_LENGTH];
            printf("Enter password: ");
            scanf("%s", password);
            add_password(password);
            break;
        case 2:
            int length;
            printf("Enter password length: ");
            scanf("%d", &length);
            generate_password(length);
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }
    return 0;
}