//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUM_ENTRIES 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Person;

typedef struct {
    Person entries[MAX_NUM_ENTRIES];
    int num_entries;
} Phonebook;

void initialize_phonebook(Phonebook *phonebook) {
    phonebook->num_entries = 0;
}

int add_entry(Phonebook *phonebook, char *name, int age) {
    if (phonebook->num_entries >= MAX_NUM_ENTRIES) {
        return -1;
    }

    strncpy(phonebook->entries[phonebook->num_entries].name, name, MAX_NAME_LENGTH);
    phonebook->entries[phonebook->num_entries].age = age;
    phonebook->num_entries++;

    return 0;
}

int search_by_name(Phonebook *phonebook, char *name) {
    for (int i = 0; i < phonebook->num_entries; i++) {
        if (strcmp(phonebook->entries[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

int main() {
    Phonebook phonebook;
    initialize_phonebook(&phonebook);

    add_entry(&phonebook, "Sir William", 35);
    add_entry(&phonebook, "Lady Isabella", 28);
    add_entry(&phonebook, "Sir Richard", 42);
    add_entry(&phonebook, "Lady Catherine", 30);

    int index = search_by_name(&phonebook, "Lady Isabella");
    if (index!= -1) {
        printf("Found entry for Lady Isabella at index %d\n", index);
    } else {
        printf("Entry not found\n");
    }

    return 0;
}