//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Definition of a phone book entry
typedef struct {
    char name[50];  // Name of the person
    char phone[20];  // Phone number
} phone_book_entry;

// Definition of a phone book
typedef struct {
    int capacity;  // Capacity of the phone book
    phone_book_entry entries[100];  // Array of phone book entries
} phone_book;

// Function to initialize a phone book with a given capacity
phone_book init_phone_book(int capacity) {
    phone_book pb;
    pb.capacity = capacity;
    for (int i = 0; i < capacity; i++) {
        pb.entries[i].name[0] = '\0';
        pb.entries[i].phone[0] = '\0';
    }
    return pb;
}

// Function to add a new entry to the phone book
void add_entry(phone_book* pb, char name[50], char phone[20]) {
    int i = pb->capacity - 1;
    while (i >= 0 && strlen(pb->entries[i].name) >= strlen(name)) {
        i--;
    }
    if (i < 0) {
        printf("Phone book is full. No more entries can be added.\n");
        return;
    }
    strcpy(pb->entries[i].name, name);
    strcpy(pb->entries[i].phone, phone);
}

// Function to search for an entry in the phone book
phone_book_entry* search_entry(phone_book* pb, char name[50]) {
    int i = 0;
    while (i < pb->capacity && strcmp(pb->entries[i].name, name) != 0) {
        i++;
    }
    if (i < pb->capacity) {
        return &pb->entries[i];
    } else {
        return NULL;
    }
}

// Function to print all entries in the phone book
void print_phone_book(phone_book* pb) {
    int i = 0;
    for (; i < pb->capacity; i++) {
        printf("%d. %s %s\n", i + 1, pb->entries[i].name, pb->entries[i].phone);
    }
}

int main() {
    phone_book pb = init_phone_book(100);

    // Add some entries to the phone book
    add_entry(&pb, "John Doe", "555-1234");
    add_entry(&pb, "Jane Doe", "555-5678");
    add_entry(&pb, "Bob Smith", "555-9012");

    // Search for an entry in the phone book
    phone_book_entry* entry = search_entry(&pb, "Jane Doe");
    if (entry != NULL) {
        printf("Jane Doe's phone number is %s\n", entry->phone);
    } else {
        printf("No such entry in the phone book\n");
    }

    // Print all entries in the phone book
    print_phone_book(&pb);

    return 0;
}