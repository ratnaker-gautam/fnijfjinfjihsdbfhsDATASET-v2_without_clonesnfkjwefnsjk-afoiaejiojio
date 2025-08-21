//GEMINI-pro DATASET v1.0 Category: Password management ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 100

struct password {
    char name[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
};

struct password_manager {
    struct password passwords[MAX_PASSWORDS];
    int num_passwords;
};

struct password_manager *create_password_manager() {
    struct password_manager *pm = malloc(sizeof(struct password_manager));
    if (pm == NULL) {
        return NULL;
    }

    pm->num_passwords = 0;

    return pm;
}

void destroy_password_manager(struct password_manager *pm) {
    free(pm);
}

bool add_password(struct password_manager *pm, const char *name, const char *password) {
    if (pm->num_passwords == MAX_PASSWORDS) {
        return false;
    }

    strcpy(pm->passwords[pm->num_passwords].name, name);
    strcpy(pm->passwords[pm->num_passwords].password, password);
    pm->num_passwords++;

    return true;
}

bool get_password(struct password_manager *pm, const char *name, char *password) {
    for (int i = 0; i < pm->num_passwords; i++) {
        if (strcmp(pm->passwords[i].name, name) == 0) {
            strcpy(password, pm->passwords[i].password);
            return true;
        }
    }

    return false;
}

int main() {
    struct password_manager *pm = create_password_manager();
    if (pm == NULL) {
        return 1;
    }

    add_password(pm, "email", "hunter2");
    add_password(pm, "bank", "123456");
    add_password(pm, "social media", "password123");

    char password[MAX_PASSWORD_LENGTH];
    if (get_password(pm, "email", password)) {
        printf("Your email password is: %s\n", password);
    } else {
        printf("Password not found.\n");
    }

    destroy_password_manager(pm);

    return 0;
}