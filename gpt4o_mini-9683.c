//GPT-4o-mini DATASET v1.0 Category: Password management ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_TITLE_LENGTH 50
#define MAX_PASSWORD_LENGTH 100

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} PasswordEntry;

typedef struct {
    PasswordEntry entries[MAX_PASSWORDS];
    int count;
} PasswordManager;

void init_password_manager(PasswordManager *pm) {
    pm->count = 0;
}

void add_password(PasswordManager *pm) {
    if (pm->count >= MAX_PASSWORDS) {
        printf("Password storage is full.\n");
        return;
    }
    PasswordEntry entry;
    
    printf("Enter title for the password: ");
    scanf("%s", entry.title);
    
    printf("Enter password: ");
    scanf("%s", entry.password);
    
    pm->entries[pm->count] = entry;
    pm->count++;
    printf("Password for '%s' added successfully!\n", entry.title);
}

void view_passwords(PasswordManager *pm) {
    if (pm->count == 0) {
        printf("No passwords stored.\n");
        return;
    }
    printf("Stored Passwords:\n");
    for (int i = 0; i < pm->count; i++) {
        printf("%d. %s\n", i + 1, pm->entries[i].title);
    }
}

void delete_password(PasswordManager *pm) {
    int index;
    view_passwords(pm);
    if (pm->count == 0) return;

    printf("Enter the number of the password to delete: ");
    scanf("%d", &index);

    if (index < 1 || index > pm->count) {
        printf("Invalid index. No password deleted.\n");
        return;
    }

    for (int i = index - 1; i < pm->count - 1; i++) {
        pm->entries[i] = pm->entries[i + 1];
    }
    pm->count--;
    printf("Password deleted successfully!\n");
}

void save_passwords(PasswordManager *pm) {
    FILE *file = fopen("passwords.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    for (int i = 0; i < pm->count; i++) {
        fprintf(file, "%s|%s\n", pm->entries[i].title, pm->entries[i].password);
    }
    fclose(file);
    printf("Passwords saved successfully!\n");
}

void load_passwords(PasswordManager *pm) {
    FILE *file = fopen("passwords.txt", "r");
    if (file == NULL) {
        printf("No saved passwords to load.\n");
        return;
    }
    while (fscanf(file, "%49[^|]|%99s\n", pm->entries[pm->count].title, pm->entries[pm->count].password) != EOF) {
        pm->count++;
        if (pm->count >= MAX_PASSWORDS) break;
    }
    fclose(file);
    printf("Passwords loaded successfully!\n");
}

void display_menu() {
    printf("\nPassword Manager\n");
    printf("1. Add Password\n");
    printf("2. View Passwords\n");
    printf("3. Delete Password\n");
    printf("4. Save Passwords\n");
    printf("5. Load Passwords\n");
    printf("6. Exit\n");
}

int main() {
    PasswordManager pm;
    init_password_manager(&pm);
    load_passwords(&pm);

    int choice;
    do {
        display_menu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                add_password(&pm);
                break;
            case 2:
                view_passwords(&pm);
                break;
            case 3:
                delete_password(&pm);
                break;
            case 4:
                save_passwords(&pm);
                break;
            case 5:
                load_passwords(&pm);
                break;
            case 6:
                printf("Exiting the Password Manager. Goodbye!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}