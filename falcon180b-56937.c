//Falcon-180B DATASET v1.0 Category: Database querying ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LEN 20
#define MAX_VALUE_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} Entry;

void add_entry(Entry entries[], int num_entries, char* name, char* value) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Too many entries.\n");
        return;
    }

    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Error: Duplicate entry.\n");
            return;
        }
    }

    strcpy(entries[num_entries].name, name);
    strcpy(entries[num_entries].value, value);
    num_entries++;
}

void delete_entry(Entry entries[], int num_entries, char* name) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            memmove(&entries[i], &entries[i+1], sizeof(Entry) * (num_entries - i - 1));
            num_entries--;
            break;
        }
    }
}

void print_entries(Entry entries[], int num_entries) {
    printf("Name\tValue\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s\n", entries[i].name, entries[i].value);
    }
}

int main() {
    Entry entries[MAX_ENTRIES];
    int num_entries = 0;

    add_entry(entries, num_entries, "King", "Arthur Pendragon");
    add_entry(entries, num_entries, "Queen", "Guinevere");
    add_entry(entries, num_entries, "Knight", "Sir Lancelot");
    add_entry(entries, num_entries, "Wizard", "Merlin");

    print_entries(entries, num_entries);

    delete_entry(entries, num_entries, "Knight");

    print_entries(entries, num_entries);

    return 0;
}