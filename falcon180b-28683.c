//Falcon-180B DATASET v1.0 Category: Password management ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 20

struct Password {
    char name[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
};

void create_password(struct Password *password) {
    printf("Enter the name for the password: ");
    scanf("%s", password->name);

    printf("Enter the password: ");
    scanf("%s", password->password);
}

void display_passwords(struct Password passwords[], int num_passwords) {
    printf("Passwords:\n");
    for (int i = 0; i < num_passwords; i++) {
        printf("%s - %s\n", passwords[i].name, passwords[i].password);
    }
}

void save_passwords(struct Password passwords[], int num_passwords, FILE *file) {
    fprintf(file, "Passwords:\n");
    for (int i = 0; i < num_passwords; i++) {
        fprintf(file, "%s - %s\n", passwords[i].name, passwords[i].password);
    }
}

void load_passwords(struct Password passwords[], int num_passwords, FILE *file) {
    char line[MAX_PASSWORD_LENGTH];
    while (fgets(line, MAX_PASSWORD_LENGTH, file)!= NULL) {
        if (strlen(line) == 0) {
            continue;
        }

        char *name = strtok(line, " - ");
        char *password = strtok(NULL, " - ");

        strcpy(passwords[num_passwords].name, name);
        strcpy(passwords[num_passwords].password, password);

        num_passwords++;
    }
}

int main() {
    struct Password passwords[MAX_PASSWORDS];
    int num_passwords = 0;

    FILE *file = fopen("passwords.txt", "r");
    if (file!= NULL) {
        load_passwords(passwords, num_passwords, file);
        fclose(file);
    }

    while (1) {
        int choice = 0;

        printf("1. Create password\n");
        printf("2. Display passwords\n");
        printf("3. Save passwords\n");
        printf("4. Exit\n");

        scanf("%d", &choice);

        switch (choice) {
        case 1:
            if (num_passwords >= MAX_PASSWORDS) {
                printf("Maximum number of passwords reached.\n");
            } else {
                struct Password *new_password = &passwords[num_passwords];
                create_password(new_password);
                num_passwords++;
            }
            break;

        case 2:
            display_passwords(passwords, num_passwords);
            break;

        case 3:
            FILE *save_file = fopen("passwords.txt", "w");
            if (save_file!= NULL) {
                save_passwords(passwords, num_passwords, save_file);
                fclose(save_file);
            }
            break;

        case 4:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}