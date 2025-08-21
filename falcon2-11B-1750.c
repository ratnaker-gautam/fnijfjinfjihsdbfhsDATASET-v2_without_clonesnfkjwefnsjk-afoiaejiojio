//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_NAME_LENGTH 50
#define MAX_PHONE_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone[MAX_PHONE_LENGTH];
} PhoneBookEntry;

typedef struct {
    PhoneBookEntry entries[MAX_ENTRIES];
    int numEntries;
} PhoneBook;

PhoneBook* createPhoneBook() {
    PhoneBook* pb = (PhoneBook*)malloc(sizeof(PhoneBook));
    if (!pb) {
        fprintf(stderr, "Memory allocation failed\n");
        return NULL;
    }
    pb->numEntries = 0;
    return pb;
}

void destroyPhoneBook(PhoneBook* pb) {
    free(pb);
}

int hashFunc(const char* name, int len) {
    return (len + 1) % MAX_ENTRIES;
}

PhoneBookEntry* getEntry(PhoneBook* pb, const char* name) {
    int index = hashFunc(name, strlen(name));
    for (int i = 0; i < pb->numEntries; i++) {
        if (strcmp(pb->entries[i].name, name) == 0) {
            return &pb->entries[i];
        }
    }
    return NULL;
}

void addEntry(PhoneBook* pb, const char* name, const char* phone) {
    PhoneBookEntry* entry = getEntry(pb, name);
    if (entry) {
        strcpy(entry->phone, phone);
        return;
    }
    if (pb->numEntries >= MAX_ENTRIES) {
        fprintf(stderr, "Phone book is full\n");
        return;
    }
    strcpy(pb->entries[pb->numEntries].name, name);
    strcpy(pb->entries[pb->numEntries].phone, phone);
    pb->numEntries++;
}

void deleteEntry(PhoneBook* pb, const char* name) {
    PhoneBookEntry* entry = getEntry(pb, name);
    if (!entry) {
        fprintf(stderr, "Entry not found\n");
        return;
    }
    for (int i = pb->numEntries - 1; i >= 0; i--) {
        if (strcmp(pb->entries[i].name, name) == 0) {
            for (int j = i; j < pb->numEntries - 1; j++) {
                pb->entries[j] = pb->entries[j + 1];
            }
            pb->numEntries--;
            return;
        }
    }
}

void searchEntry(PhoneBook* pb, const char* name) {
    PhoneBookEntry* entry = getEntry(pb, name);
    if (entry) {
        printf("Name: %s\nPhone: %s\n\n", entry->name, entry->phone);
    } else {
        printf("Entry not found\n");
    }
}

int main() {
    PhoneBook* pb = createPhoneBook();
    if (!pb) {
        return 1;
    }
    addEntry(pb, "John", "1234567890");
    addEntry(pb, "Jane", "9876543210");
    searchEntry(pb, "John");
    searchEntry(pb, "Jane");
    deleteEntry(pb, "John");
    searchEntry(pb, "John");
    destroyPhoneBook(pb);
    return 0;
}