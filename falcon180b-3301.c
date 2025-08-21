//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define structure for phone book entry
typedef struct {
    char name[50];
    char phone[15];
} entry;

// Function to add an entry to the phone book
void add_entry(entry *book, int size, int count, char name[], char phone[]) {
    if (count < size) {
        strcpy(book[count].name, name);
        strcpy(book[count].phone, phone);
        count++;
    }
    else {
        printf("Phone book is full!\n");
    }
}

// Function to search for an entry in the phone book
int search_entry(entry *book, int size, int count, char name[]) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(book[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to delete an entry from the phone book
void delete_entry(entry *book, int size, int count, int index) {
    int i;
    for (i = index; i < count - 1; i++) {
        strcpy(book[i].name, book[i+1].name);
        strcpy(book[i].phone, book[i+1].phone);
    }
    count--;
}

// Function to display the contents of the phone book
void display_entries(entry *book, int size, int count) {
    int i;
    for (i = 0; i < count; i++) {
        printf("Name: %s\nPhone: %s\n", book[i].name, book[i].phone);
    }
}

// Main function
int main() {
    entry book[100];
    int size = sizeof(book)/sizeof(book[0]);
    int count = 0;

    // Initialize phone book with default entries
    strcpy(book[0].name, "John Doe");
    strcpy(book[0].phone, "123-456-7890");
    strcpy(book[1].name, "Jane Doe");
    strcpy(book[1].phone, "987-654-3210");
    count = 2;

    // Get user input for adding, searching, or deleting an entry
    char choice;
    printf("Enter A to add an entry, S to search for an entry, or D to delete an entry: ");
    scanf("%c", &choice);

    // Add an entry
    if (choice == 'A' || choice == 'a') {
        char name[50], phone[15];
        printf("Enter name: ");
        scanf("%s", name);
        printf("Enter phone number: ");
        scanf("%s", phone);
        add_entry(book, size, count, name, phone);
    }

    // Search for an entry
    else if (choice == 'S' || choice =='s') {
        char name[50];
        printf("Enter name to search for: ");
        scanf("%s", name);
        int index = search_entry(book, size, count, name);
        if (index!= -1) {
            printf("Name: %s\nPhone: %s\n", book[index].name, book[index].phone);
        }
        else {
            printf("Entry not found!\n");
        }
    }

    // Delete an entry
    else if (choice == 'D' || choice == 'd') {
        int index;
        printf("Enter index of entry to delete: ");
        scanf("%d", &index);
        delete_entry(book, size, count, index);
    }

    // Display all entries
    else {
        display_entries(book, size, count);
    }

    return 0;
}