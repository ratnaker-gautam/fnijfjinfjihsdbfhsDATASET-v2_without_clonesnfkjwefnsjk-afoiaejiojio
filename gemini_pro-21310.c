//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int age;
    char *address;
} person;

typedef struct {
    int index;
    int value;
} index_entry;

int compare_index_entries(const void *a, const void *b) {
    index_entry *entry1 = (index_entry *)a;
    index_entry *entry2 = (index_entry *)b;

    if (entry1->value < entry2->value) {
        return -1;
    } else if (entry1->value > entry2->value) {
        return 1;
    } else {
        return 0;
    }
}

void print_person(person *p) {
    printf("Name: %s\n", p->name);
    printf("Age: %d\n", p->age);
    printf("Address: %s\n", p->address);
    printf("\n");
}

int main() {
    // Create an array of people
    person people[] = {
        {"John", 30, "123 Main Street"},
        {"Mary", 25, "456 Elm Street"},
        {"Bob", 40, "789 Oak Street"},
        {"Alice", 35, "1011 Maple Street"},
        {"Tom", 28, "1213 Pine Street"},
    };

    // Create an array of index entries
    index_entry indexes[5];

    // Initialize the index entries
    for (int i = 0; i < 5; i++) {
        indexes[i].index = i;
        indexes[i].value = people[i].age;
    }

    // Sort the index entries by value
    qsort(indexes, 5, sizeof(index_entry), compare_index_entries);

    // Print the sorted people
    for (int i = 0; i < 5; i++) {
        print_person(&people[indexes[i].index]);
    }

    return 0;
}