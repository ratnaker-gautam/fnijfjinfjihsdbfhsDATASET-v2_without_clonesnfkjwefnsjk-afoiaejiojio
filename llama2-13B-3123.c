//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

#define MAX_PASSWORDS 1024
#define MAX_ENTRIES 64

typedef struct {
    char *password;
    char *username;
} entry_t;

entry_t entries[MAX_ENTRIES];
int entry_count = 0;

void init_entries(void);
void add_entry(const char *password, const char *username);
void remove_entry(const char *password);
void print_entries(void);

int main(void) {
    init_entries();

    // Add some entries
    add_entry("password1", "username1");
    add_entry("password2", "username2");
    add_entry("password3", "username3");

    // Remove an entry
    remove_entry("password2");

    // Print the remaining entries
    print_entries();

    return 0;
}

void init_entries(void) {
    // Initialize the array of entries
    for (int i = 0; i < MAX_ENTRIES; i++) {
        entries[i].password = NULL;
        entries[i].username = NULL;
    }
}

void add_entry(const char *password, const char *username) {
    // Check if the password is already in the list
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(entries[i].password, password) == 0) {
            // Password already in the list, just update the username
            entries[i].username = username;
            return;
        }
    }

    // Password not in the list, add a new entry
    entry_t *new_entry = malloc(sizeof(entry_t));
    new_entry->password = password;
    new_entry->username = username;
    memcpy(&entries[entry_count], new_entry, sizeof(entry_t));
    entry_count++;
}

void remove_entry(const char *password) {
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (strcmp(entries[i].password, password) == 0) {
            // Found the entry to remove, just mark it as invalid
            entries[i].password = NULL;
            return;
        }
    }
}

void print_entries(void) {
    for (int i = 0; i < entry_count; i++) {
        if (entries[i].password != NULL) {
            printf("Password: %s\n", entries[i].password);
            printf("Username: %s\n", entries[i].username);
        }
    }
}