//GPT-4o-mini DATASET v1.0 Category: Password management ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 100

struct PasswordEntry {
    char site[MAX_LENGTH];
    char username[MAX_LENGTH];
    char password[MAX_LENGTH];
};

struct PasswordManager {
    struct PasswordEntry entries[MAX_ENTRIES];
    int count;
};

void initManager(struct PasswordManager* manager) {
    manager->count = 0;
}

void addEntry(struct PasswordManager* manager, const char* site, const char* username, const char* password) {
    if (manager->count >= MAX_ENTRIES) {
        printf("Error: Password storage full!\n");
        return;
    }
    strcpy(manager->entries[manager->count].site, site);
    strcpy(manager->entries[manager->count].username, username);
    strcpy(manager->entries[manager->count].password, password);
    manager->count++;
    printf("Added entry for %s\n", site);
}

void listEntries(const struct PasswordManager* manager) {
    printf("Stored Passwords:\n");
    for (int i = 0; i < manager->count; i++) {
        printf("Site: %s, Username: %s\n", manager->entries[i].site, manager->entries[i].username);
    }
}

int findEntry(const struct PasswordManager* manager, const char* site) {
    for (int i = 0; i < manager->count; i++) {
        if (strcmp(manager->entries[i].site, site) == 0) {
            return i; // Found
        }
    }
    return -1; // Not found
}

void updatePassword(struct PasswordManager* manager, const char* site, const char* newPassword) {
    int index = findEntry(manager, site);
    if (index != -1) {
        strcpy(manager->entries[index].password, newPassword);
        printf("Password for %s updated successfully!\n", site);
    } else {
        printf("Entry not found!\n");
    }
}

void deleteEntry(struct PasswordManager* manager, const char* site) {
    int index = findEntry(manager, site);
    if (index != -1) {
        for (int i = index; i < manager->count - 1; i++) {
            manager->entries[i] = manager->entries[i + 1];
        }
        manager->count--;
        printf("Deleted entry for %s.\n", site);
    } else {
        printf("No entry found for %s.\n", site);
    }
}

void getUserInput(char* buffer, int length) {
    fgets(buffer, length, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
}

int main() {
    struct PasswordManager manager;
    initManager(&manager);

    while (1) {
        printf("\n--- Password Manager Menu ---\n");
        printf("1. Add Password\n");
        printf("2. List Passwords\n");
        printf("3. Update Password\n");
        printf("4. Delete Password\n");
        printf("5. Exit\n");
        printf("Select an option: ");

        int choice;
        scanf("%d", &choice);
        getchar(); // Consume newline left by scanf

        if (choice == 5) {
            break;
        }

        char site[MAX_LENGTH];
        char username[MAX_LENGTH];
        char password[MAX_LENGTH];

        switch (choice) {
            case 1:
                printf("Enter site: ");
                getUserInput(site, MAX_LENGTH);
                printf("Enter username: ");
                getUserInput(username, MAX_LENGTH);
                printf("Enter password: ");
                getUserInput(password, MAX_LENGTH);
                addEntry(&manager, site, username, password);
                break;

            case 2:
                listEntries(&manager);
                break;

            case 3:
                printf("Enter site to update: ");
                getUserInput(site, MAX_LENGTH);
                printf("Enter new password: ");
                getUserInput(password, MAX_LENGTH);
                updatePassword(&manager, site, password);
                break;

            case 4:
                printf("Enter site to delete: ");
                getUserInput(site, MAX_LENGTH);
                deleteEntry(&manager, site);
                break;

            default:
                printf("Invalid option! Please choose again.\n");
        }
    }
    printf("Exiting Password Manager. Goodbye!\n");
    return 0;
}