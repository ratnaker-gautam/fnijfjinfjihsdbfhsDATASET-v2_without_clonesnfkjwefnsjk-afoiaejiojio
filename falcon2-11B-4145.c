//Falcon2-11B DATASET v1.0 Category: Password management ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LEN 20

typedef struct {
    char password[MAX_PASSWORD_LEN + 1];
    char user[MAX_PASSWORD_LEN + 1];
} Password;

typedef struct {
    int index;
    Password passwords[MAX_PASSWORDS];
} PasswordManager;

PasswordManager* createPasswordManager() {
    PasswordManager* manager = malloc(sizeof(PasswordManager));
    if (manager == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    manager->index = 0;
    return manager;
}

void addPassword(PasswordManager* manager, char* password, char* user) {
    Password* p = &manager->passwords[manager->index];
    strncpy(p->password, password, MAX_PASSWORD_LEN);
    strncpy(p->user, user, MAX_PASSWORD_LEN);
    manager->index++;
}

void deletePassword(PasswordManager* manager, char* password) {
    int index = -1;
    for (int i = 0; i < manager->index; i++) {
        if (strcmp(manager->passwords[i].password, password) == 0) {
            index = i;
            break;
        }
    }
    if (index!= -1) {
        for (int i = index; i < manager->index - 1; i++) {
            strcpy(manager->passwords[i].password, manager->passwords[i + 1].password);
            strcpy(manager->passwords[i].user, manager->passwords[i + 1].user);
        }
        manager->index--;
    }
}

char* getPassword(PasswordManager* manager, char* password) {
    int index = -1;
    for (int i = 0; i < manager->index; i++) {
        if (strcmp(manager->passwords[i].password, password) == 0) {
            index = i;
            break;
        }
    }
    if (index!= -1) {
        char* user = malloc(sizeof(char) * (strlen(manager->passwords[index].user) + 1));
        strcpy(user, manager->passwords[index].user);
        return user;
    }
    return NULL;
}

void freePasswordManager(PasswordManager* manager) {
    free(manager);
}

int main() {
    PasswordManager* manager = createPasswordManager();
    addPassword(manager, "password123", "user123");
    addPassword(manager, "abc123", "user456");
    addPassword(manager, "def789", "user789");
    printf("%s\n", getPassword(manager, "abc123"));
    deletePassword(manager, "abc123");
    printf("%s\n", getPassword(manager, "abc123"));
    freePasswordManager(manager);
    return 0;
}