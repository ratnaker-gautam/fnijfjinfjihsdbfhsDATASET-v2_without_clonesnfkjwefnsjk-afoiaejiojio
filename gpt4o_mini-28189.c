//GPT-4o-mini DATASET v1.0 Category: Password management ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_PASSWORD_LENGTH 256
#define MAX_USERNAME_LENGTH 64

typedef struct {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} Account;

typedef struct {
    Account accounts[MAX_ACCOUNTS];
    int count;
} PasswordManager;

void initialize(PasswordManager* pm) {
    pm->count = 0;
}

int add_account(PasswordManager* pm, const char* username, const char* password) {
    if (pm->count >= MAX_ACCOUNTS) {
        printf("Account limit reached!\n");
        return -1;
    }

    for (int i = 0; i < pm->count; ++i) {
        if (strcmp(pm->accounts[i].username, username) == 0) {
            printf("Username already exists!\n");
            return -1;
        }
    }

    strcpy(pm->accounts[pm->count].username, username);
    strcpy(pm->accounts[pm->count].password, password);
    pm->count++;
    printf("Account added successfully!\n");
    return 0;
}

int delete_account(PasswordManager* pm, const char* username) {
    for (int i = 0; i < pm->count; ++i) {
        if (strcmp(pm->accounts[i].username, username) == 0) {
            for (int j = i; j < pm->count - 1; ++j) {
                pm->accounts[j] = pm->accounts[j + 1];
            }
            pm->count--;
            printf("Account deleted successfully!\n");
            return 0;
        }
    }
    printf("Account not found!\n");
    return -1;
}

void list_accounts(PasswordManager* pm) {
    if (pm->count == 0) {
        printf("No accounts stored.\n");
        return;
    }

    printf("Stored Accounts:\n");
    for (int i = 0; i < pm->count; ++i) {
        printf("%d: %s\n", i + 1, pm->accounts[i].username);
    }
}

int find_account(PasswordManager* pm, const char* username) {
    for (int i = 0; i < pm->count; ++i) {
        if (strcmp(pm->accounts[i].username, username) == 0) {
            printf("Account found! Username: %s, Password: %s\n", 
                   pm->accounts[i].username, pm->accounts[i].password);
            return 0;
        }
    }
    printf("Account not found!\n");
    return -1;
}

void save_to_file(PasswordManager* pm, const char* filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    for (int i = 0; i < pm->count; ++i) {
        fprintf(file, "%s:%s\n", pm->accounts[i].username, pm->accounts[i].password);
    }
    fclose(file);
    printf("Accounts saved to file %s successfully!\n", filename);
}

void load_from_file(PasswordManager* pm, const char* filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }
    
    char line[512];
    while (fgets(line, sizeof(line), file) && pm->count < MAX_ACCOUNTS) {
        char *username = strtok(line, ":");
        char *password = strtok(NULL, "\n");
        if (username && password) {
            add_account(pm, username, password);
        }
    }
    fclose(file);
    printf("Accounts loaded from file %s successfully!\n", filename);
}

void display_menu() {
    printf("\nPassword Manager Menu:\n");
    printf("1. Add Account\n");
    printf("2. Delete Account\n");
    printf("3. List Accounts\n");
    printf("4. Find Account\n");
    printf("5. Save Accounts to File\n");
    printf("6. Load Accounts from File\n");
    printf("7. Exit\n");
    printf("Choose an option: ");
}

int main() {
    PasswordManager pm;
    initialize(&pm);
    char filename[] = "accounts.txt";

    int choice;
    while (1) {
        display_menu();
        scanf("%d", &choice);
        getchar();  // consume newline

        if (choice == 1) {
            char username[MAX_USERNAME_LENGTH];
            char password[MAX_PASSWORD_LENGTH];

            printf("Enter username: ");
            fgets(username, MAX_USERNAME_LENGTH, stdin);
            username[strcspn(username, "\n")] = 0;  // remove newline

            printf("Enter password: ");
            fgets(password, MAX_PASSWORD_LENGTH, stdin);
            password[strcspn(password, "\n")] = 0;  // remove newline

            add_account(&pm, username, password);
        } else if (choice == 2) {
            char username[MAX_USERNAME_LENGTH];
            printf("Enter username to delete: ");
            fgets(username, MAX_USERNAME_LENGTH, stdin);
            username[strcspn(username, "\n")] = 0;  // remove newline

            delete_account(&pm, username);
        } else if (choice == 3) {
            list_accounts(&pm);
        } else if (choice == 4) {
            char username[MAX_USERNAME_LENGTH];
            printf("Enter username to find: ");
            fgets(username, MAX_USERNAME_LENGTH, stdin);
            username[strcspn(username, "\n")] = 0;  // remove newline 

            find_account(&pm, username);
        } else if (choice == 5) {
            save_to_file(&pm, filename);
        } else if (choice == 6) {
            load_from_file(&pm, filename);
        } else if (choice == 7) {
            printf("Exiting...\n");
            break;
        } else {
            printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}