//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a phone book entry.
typedef struct {
    char name[50];
    char phone[15];
} phone_entry;

// Define the structure of a phone book.
typedef struct {
    int num_entries;
    phone_entry entries[100];
} phone_book;

// Function to add an entry to the phone book.
void add_entry(phone_book *pb, char *name, char *phone) {
    pb->entries[pb->num_entries].name[0] = '\0';
    pb->entries[pb->num_entries].phone[0] = '\0';
    strcpy(pb->entries[pb->num_entries].name, name);
    strcpy(pb->entries[pb->num_entries].phone, phone);
    pb->num_entries++;
}

// Function to search for an entry in the phone book.
int search_entry(phone_book *pb, char *name) {
    int i;
    for (i = 0; i < pb->num_entries; i++) {
        if (strcmp(pb->entries[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to print the phone book.
void print_book(phone_book *pb) {
    int i;
    for (i = 0; i < pb->num_entries; i++) {
        printf("%s - %s\n", pb->entries[i].name, pb->entries[i].phone);
    }
}

// Main function to test the phone book.
int main() {
    phone_book pb;
    pb.num_entries = 0;

    // Add some entries to the phone book.
    add_entry(&pb, "Ada Lovelace", "555-1234");
    add_entry(&pb, "Grace Hopper", "555-5678");
    add_entry(&pb, "Alan Turing", "555-9876");

    // Search for an entry.
    int index = search_entry(&pb, "Ada Lovelace");
    if (index == -1) {
        printf("Entry not found.\n");
    } else {
        printf("Entry found at index %d.\n", index);
    }

    // Print the phone book.
    print_book(&pb);

    return 0;
}