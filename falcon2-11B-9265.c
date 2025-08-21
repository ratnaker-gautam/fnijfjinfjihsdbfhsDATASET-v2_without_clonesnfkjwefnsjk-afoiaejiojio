//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: all-encompassing
#include <stdio.h>
#include <string.h>

typedef struct {
    char name[100];
    char phone[20];
} Entry;

typedef struct {
    Entry entries[100];
    int numEntries;
} PhoneBook;

void addEntry(PhoneBook *pb, const char *name, const char *phone) {
    Entry entry;
    strcpy(entry.name, name);
    strcpy(entry.phone, phone);
    pb->entries[pb->numEntries++] = entry;
}

void searchEntry(PhoneBook *pb, const char *name) {
    for (int i = 0; i < pb->numEntries; i++) {
        if (strcmp(pb->entries[i].name, name) == 0) {
            printf("Name: %s\n", pb->entries[i].name);
            printf("Phone: %s\n", pb->entries[i].phone);
            return;
        }
    }
    printf("Entry not found\n");
}

void displayEntries(PhoneBook *pb) {
    printf("Entries:\n");
    for (int i = 0; i < pb->numEntries; i++) {
        printf("Name: %s\n", pb->entries[i].name);
        printf("Phone: %s\n", pb->entries[i].phone);
    }
}

int main() {
    PhoneBook pb;
    memset(&pb, 0, sizeof(PhoneBook));

    addEntry(&pb, "John Doe", "555-1234");
    addEntry(&pb, "Jane Smith", "555-5678");

    searchEntry(&pb, "John Doe");
    searchEntry(&pb, "Jane Smith");
    searchEntry(&pb, "Alice");

    displayEntries(&pb);

    return 0;
}