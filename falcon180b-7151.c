//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a phone book entry
typedef struct {
    char name[50];
    char phone[15];
} entry;

// Function to add a new entry to the phone book
void add_entry(entry* book, int size, int count, char* name, char* phone) {
    if (count >= size) {
        printf("Phone book is full!\n");
        return;
    }
    strcpy(book[count].name, name);
    strcpy(book[count].phone, phone);
    count++;
}

// Function to search for an entry in the phone book
int search_entry(entry* book, int size, int count, char* name) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(book[i].name, name) == 0) {
            printf("Found entry: %s - %s\n", book[i].name, book[i].phone);
            return i;
        }
    }
    printf("Entry not found!\n");
    return -1;
}

// Function to delete an entry from the phone book
void delete_entry(entry* book, int size, int count, int index) {
    if (index >= 0 && index < count) {
        count--;
        while (index < count) {
            book[index] = book[index + 1];
            index++;
        }
        printf("Entry deleted!\n");
    } else {
        printf("Invalid index!\n");
    }
}

// Function to display all entries in the phone book
void display_entries(entry* book, int size, int count) {
    int i;
    printf("Phone Book:\n");
    for (i = 0; i < count; i++) {
        printf("%s - %s\n", book[i].name, book[i].phone);
    }
}

int main() {
    entry phonebook[100];
    int size = sizeof(phonebook) / sizeof(phonebook[0]);
    int count = 0;

    // Initialize the phone book
    strcpy(phonebook[0].name, "John Doe");
    strcpy(phonebook[0].phone, "123-456-7890");
    count++;

    // Add a new entry
    add_entry(phonebook, size, count, "Jane Smith", "098-765-4321");

    // Search for an entry
    int index = search_entry(phonebook, size, count, "John Doe");
    if (index >= 0) {
        delete_entry(phonebook, size, count, index);
    }

    // Display all entries
    display_entries(phonebook, size, count);

    return 0;
}