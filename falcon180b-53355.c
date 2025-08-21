//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char *name, char *value) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: maximum number of entries reached.\n");
        return;
    }
    strcpy(entries[num_entries].name, name);
    strcpy(entries[num_entries].value, value);
    num_entries++;
}

void delete_entry(char *name) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            memmove(&entries[i], &entries[i+1], sizeof(entry_t) * (num_entries - i - 1));
            num_entries--;
            return;
        }
    }
    printf("Error: entry not found.\n");
}

void print_entries() {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("%s: %s\n", entries[i].name, entries[i].value);
    }
}

int main() {
    char command[100];
    while (1) {
        printf("> ");
        fgets(command, sizeof(command), stdin);
        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strcmp(command, "add") == 0) {
            char name[MAX_NAME_LENGTH], value[MAX_VALUE_LENGTH];
            sscanf(command, "add %s %s", name, value);
            add_entry(name, value);
        } else if (strcmp(command, "delete") == 0) {
            char name[MAX_NAME_LENGTH];
            sscanf(command, "delete %s", name);
            delete_entry(name);
        } else if (strcmp(command, "print") == 0) {
            print_entries();
        } else {
            printf("Invalid command.\n");
        }
    }
    return 0;
}