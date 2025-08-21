//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define NAME_LEN 50

typedef struct {
    int id;
    char name[NAME_LEN];
} Entry;

void displayEntries(Entry* entries, int count) {
    printf("\nCurrent Entries:\n");
    printf("---------------------------\n");
    for (int i = 0; i < count; i++) {
        if (entries[i].id != -1) {
            printf("ID: %d, Name: %s\n", entries[i].id, entries[i].name);
        }
    }
    printf("---------------------------\n\n");
}

void addEntry(Entry* entries, int* count, int id, const char* name) {
    if (*count >= MAX_ENTRIES) {
        printf("Entry limit reached. Cannot add more entries.\n");
        return;
    }
    
    entries[*count].id = id;
    strncpy(entries[*count].name, name, NAME_LEN - 1);
    entries[*count].name[NAME_LEN - 1] = '\0'; // Ensure null termination
    (*count)++;
    printf("Added Entry: ID=%d, Name='%s'\n", id, name);
}

void removeEntry(Entry* entries, int* count, int id) {
    for (int i = 0; i < *count; i++) {
        if (entries[i].id == id) {
            entries[i].id = -1; // Mark as removed
            printf("Removed Entry with ID=%d\n", id);
            return;
        }
    }
    printf("Entry with ID=%d not found.\n", id);
}

void saveEntriesToFile(Entry* entries, int count, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    
    for (int i = 0; i < count; i++) {
        if (entries[i].id != -1) {
            fprintf(file, "%d,%s\n", entries[i].id, entries[i].name);
        }
    }
    
    fclose(file);
    printf("Entries saved to '%s'.\n", filename);
}

void loadEntriesFromFile(Entry* entries, int* count, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file for reading.\n");
        return;
    }

    char line[NAME_LEN + 10]; // Extra space for id and comma
    while (fgets(line, sizeof(line), file) && *count < MAX_ENTRIES) {
        int id;
        char name[NAME_LEN];
        sscanf(line, "%d,%49[^\n]", &id, name);
        addEntry(entries, count, id, name);
    }

    fclose(file);
    printf("Entries loaded from '%s'.\n", filename);
}

int main() {
    Entry* entries = (Entry*)malloc(MAX_ENTRIES * sizeof(Entry));
    if (entries == NULL) {
        perror("Failed to allocate memory");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < MAX_ENTRIES; i++) {
        entries[i].id = -1; // Initialize all entries as empty
    }

    int count = 0;
    char command[10];
    
    printf("Welcome to the Entry Management System!\n");
    
    while (1) {
        printf("Enter command (add, remove, display, save, load, exit): ");
        scanf("%s", command);

        if (strcmp(command, "add") == 0) {
            int id;
            char name[NAME_LEN];
            printf("Enter ID: ");
            scanf("%d", &id);
            printf("Enter Name: ");
            scanf(" %[^\n]", name);
            addEntry(entries, &count, id, name);
        } else if (strcmp(command, "remove") == 0) {
            int id;
            printf("Enter ID to remove: ");
            scanf("%d", &id);
            removeEntry(entries, &count, id);
        } else if (strcmp(command, "display") == 0) {
            displayEntries(entries, count);
        } else if (strcmp(command, "save") == 0) {
            saveEntriesToFile(entries, count, "entries.txt");
        } else if (strcmp(command, "load") == 0) {
            loadEntriesFromFile(entries, &count, "entries.txt");
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    free(entries);
    printf("Exiting the Entry Management System. Goodbye!\n");
    return EXIT_SUCCESS;
}