//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 1000

typedef struct {
    char name[50];
    char phone[15];
    time_t last_updated;
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* name, char* phone) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Phone book is full.\n");
        return;
    }

    strcpy(entries[num_entries].name, name);
    strcpy(entries[num_entries].phone, phone);
    entries[num_entries].last_updated = time(NULL);
    num_entries++;
}

void update_entry(int index, char* phone) {
    if (index < 0 || index >= num_entries) {
        printf("Invalid entry index.\n");
        return;
    }

    strcpy(entries[index].phone, phone);
    entries[index].last_updated = time(NULL);
}

void delete_entry(int index) {
    if (index < 0 || index >= num_entries) {
        printf("Invalid entry index.\n");
        return;
    }

    for (int i = index; i < num_entries - 1; i++) {
        strcpy(entries[i].name, entries[i+1].name);
        strcpy(entries[i].phone, entries[i+1].phone);
        entries[i].last_updated = entries[i+1].last_updated;
    }
    num_entries--;
}

void search_entry(char* name) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Name: %s\nPhone: %s\nLast updated: %s", entries[i].name, entries[i].phone, ctime(&entries[i].last_updated));
        }
    }
}

void print_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("Name: %s\nPhone: %s\nLast updated: %s", entries[i].name, entries[i].phone, ctime(&entries[i].last_updated));
    }
}

int main() {
    srand(time(NULL));

    add_entry("John Doe", "555-1234");
    add_entry("Jane Smith", "555-5678");
    add_entry("Bob Johnson", "555-9012");

    search_entry("John Doe");

    update_entry(1, "555-4321");

    print_entries();

    return 0;
}