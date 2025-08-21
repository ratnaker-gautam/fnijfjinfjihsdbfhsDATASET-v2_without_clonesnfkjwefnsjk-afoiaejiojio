//Falcon-180B DATASET v1.0 Category: Password management ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 50
#define MAX_USERNAME_LENGTH 50

typedef struct {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} Password;

int main() {
    char choice;
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    int i;

    do {
        printf("Welcome to the password management system!\n");
        printf("Please choose an option:\n");
        printf("1. Create a new account\n");
        printf("2. Log in to an existing account\n");
        printf("3. Exit\n");
        scanf("%c", &choice);

        switch(choice) {
            case '1':
                printf("Enter a username: ");
                scanf("%s", username);
                printf("Enter a password: ");
                scanf("%s", password);
                addPassword(username, password);
                printf("Account created successfully!\n");
                break;

            case '2':
                printf("Enter a username: ");
                scanf("%s", username);
                printf("Enter a password: ");
                scanf("%s", password);
                if(login(username, password)) {
                    printf("Login successful!\n");
                } else {
                    printf("Login failed.\n");
                }
                break;

            case '3':
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice.\n");
        }
    } while(choice!= '3');

    return 0;
}

void addPassword(char* username, char* password) {
    FILE* passwords = fopen("passwords.txt", "a");
    if(passwords == NULL) {
        printf("Error opening file.\n");
        return;
    }

    Password p;
    strcpy(p.username, username);
    strcpy(p.password, password);
    fwrite(&p, sizeof(Password), 1, passwords);
    fclose(passwords);
}

int login(char* username, char* password) {
    FILE* passwords = fopen("passwords.txt", "r");
    if(passwords == NULL) {
        printf("Error opening file.\n");
        return 0;
    }

    Password p;
    while(fread(&p, sizeof(Password), 1, passwords)!= 0) {
        if(strcmp(p.username, username) == 0 && strcmp(p.password, password) == 0) {
            fclose(passwords);
            return 1;
        }
    }

    fclose(passwords);
    return 0;
}