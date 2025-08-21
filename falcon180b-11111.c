//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

#define MAX_ENTRIES 10
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} entry_t;

entry_t database[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* name, char* value) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: database is full\n");
        return;
    }
    strcpy(database[num_entries].name, name);
    strcpy(database[num_entries].value, value);
    num_entries++;
}

void remove_entry(char* name) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(database[i].name, name) == 0) {
            num_entries--;
            memmove(&database[i], &database[i+1], sizeof(entry_t) * (num_entries - i));
            break;
        }
    }
}

void print_entries() {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("%s = %s\n", database[i].name, database[i].value);
    }
}

int main() {
    add_entry("name", "John");
    add_entry("age", "30");
    add_entry("city", "New York");
    print_entries();
    remove_entry("city");
    print_entries();
    return 0;
}