//Falcon-180B DATASET v1.0 Category: Password management ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 20

typedef struct {
    char name[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} Password;

void generatePassword(char* password, int length) {
    const char chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    int i;

    for (i = 0; i < length; i++) {
        password[i] = chars[rand() % (sizeof(chars) - 1)];
    }
}

int main() {
    Password passwords[MAX_PASSWORDS];
    int numPasswords = 0;

    FILE* file = fopen("passwords.txt", "r");

    if (file == NULL) {
        printf("Error: passwords.txt not found.\n");
        return 1;
    }

    char line[MAX_PASSWORD_LENGTH];
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (numPasswords == MAX_PASSWORDS) {
            printf("Error: maximum number of passwords reached.\n");
            break;
        }

        char* name = strtok(line, ":");
        char* password = strtok(NULL, ":");

        if (name == NULL || password == NULL) {
            printf("Error: invalid password format.\n");
            continue;
        }

        strcpy(passwords[numPasswords].name, name);
        strcpy(passwords[numPasswords].password, password);

        numPasswords++;
    }

    fclose(file);

    int choice;
    do {
        printf("Enter your choice:\n");
        printf("1. Add a new password\n");
        printf("2. Generate a new password\n");
        printf("3. Save passwords to file\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (numPasswords == MAX_PASSWORDS) {
                    printf("Error: maximum number of passwords reached.\n");
                } else {
                    printf("Enter the name of the password:\n");
                    scanf("%s", passwords[numPasswords].name);

                    printf("Enter the password:\n");
                    scanf("%s", passwords[numPasswords].password);

                    numPasswords++;
                    printf("Password added successfully.\n");
                }
                break;
            case 2:
                printf("Enter the length of the password (maximum %d):\n", MAX_PASSWORD_LENGTH - 1);
                int length;
                scanf("%d", &length);

                char password[MAX_PASSWORD_LENGTH];
                generatePassword(password, length);
                printf("Generated password: %s\n", password);
                break;
            case 3:
                file = fopen("passwords.txt", "w");

                if (file == NULL) {
                    printf("Error: could not open passwords.txt for writing.\n");
                    break;
                }

                for (int i = 0; i < numPasswords; i++) {
                    fprintf(file, "%s:%s\n", passwords[i].name, passwords[i].password);
                }

                fclose(file);
                printf("Passwords saved to file.\n");
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}