//GPT-4o-mini DATASET v1.0 Category: Password management ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_PASSWORDS 100
#define PASSWORD_LENGTH 50
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    char password[PASSWORD_LENGTH];
} PasswordEntry;

typedef struct {
    PasswordEntry entries[MAX_PASSWORDS];
    int count;
    pthread_mutex_t lock;
} PasswordManager;

PasswordManager manager = {.count = 0, .lock = PTHREAD_MUTEX_INITIALIZER};

void* add_password(void* arg) {
    PasswordEntry* entry = (PasswordEntry*)arg;

    pthread_mutex_lock(&manager.lock);
    if (manager.count < MAX_PASSWORDS) {
        manager.entries[manager.count++] = *entry;
        printf("Added password for %s\n", entry->name);
    } else {
        printf("Password storage is full!\n");
    }
    pthread_mutex_unlock(&manager.lock);
    return NULL;
}

void* view_passwords(void* arg) {
    pthread_mutex_lock(&manager.lock);
    printf("Stored Passwords:\n");
    for (int i = 0; i < manager.count; i++) {
        printf("Service: %s, Password: %s\n", manager.entries[i].name, manager.entries[i].password);
    }
    pthread_mutex_unlock(&manager.lock);
    return NULL;
}

void* delete_password(void* arg) {
    const char* service_name = (const char*)arg;
    pthread_mutex_lock(&manager.lock);

    for (int i = 0; i < manager.count; i++) {
        if (strcmp(manager.entries[i].name, service_name) == 0) {
            printf("Deleted password for %s\n", service_name);
            for (int j = i; j < manager.count - 1; j++) {
                manager.entries[j] = manager.entries[j + 1];
            }
            manager.count--;
            break;
        }
    }
    pthread_mutex_unlock(&manager.lock);
    return NULL;
}

void print_menu() {
    printf("1. Add Password\n");
    printf("2. View Passwords\n");
    printf("3. Delete Password\n");
    printf("4. Exit\n");
}

int main() {
    int choice;
    char name[NAME_LENGTH], password[PASSWORD_LENGTH];
    
    while (1) {
        print_menu();
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter service name: ");
                scanf("%s", name);
                printf("Enter password: ");
                scanf("%s", password);

                PasswordEntry* new_entry = (PasswordEntry*)malloc(sizeof(PasswordEntry));
                strcpy(new_entry->name, name);
                strcpy(new_entry->password, password);

                pthread_t add_thread;
                pthread_create(&add_thread, NULL, add_password, new_entry);
                pthread_detach(add_thread);
                break;

            case 2:
                pthread_t view_thread;
                pthread_create(&view_thread, NULL, view_passwords, NULL);
                pthread_detach(view_thread);
                break;

            case 3:
                printf("Enter the service name to delete: ");
                scanf("%s", name);
                pthread_t delete_thread;
                pthread_create(&delete_thread, NULL, delete_password, name);
                pthread_detach(delete_thread);
                break;

            case 4:
                printf("Exiting...\n");
                exit(0);

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}