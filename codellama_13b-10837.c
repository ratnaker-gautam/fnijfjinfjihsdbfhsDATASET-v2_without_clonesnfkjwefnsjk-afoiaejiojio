//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store phone book entries
typedef struct {
    char name[50];
    char phone[15];
} PhoneBookEntry;

// Function to add a new entry to the phone book
void addEntry(PhoneBookEntry* phoneBook, int size, char* name, char* phone) {
    // Check if the phone book is full
    if (size >= 100) {
        printf("Phone book is full.\n");
        return;
    }

    // Add the new entry to the phone book
    strcpy(phoneBook[size].name, name);
    strcpy(phoneBook[size].phone, phone);
    size++;
}

// Function to search for an entry in the phone book
int searchEntry(PhoneBookEntry* phoneBook, int size, char* name) {
    // Check if the phone book is empty
    if (size == 0) {
        printf("Phone book is empty.\n");
        return -1;
    }

    // Search for the entry in the phone book
    for (int i = 0; i < size; i++) {
        if (strcmp(phoneBook[i].name, name) == 0) {
            return i;
        }
    }

    // If the entry is not found, return -1
    return -1;
}

// Function to print all entries in the phone book
void printEntries(PhoneBookEntry* phoneBook, int size) {
    // Check if the phone book is empty
    if (size == 0) {
        printf("Phone book is empty.\n");
        return;
    }

    // Print all entries in the phone book
    for (int i = 0; i < size; i++) {
        printf("%s: %s\n", phoneBook[i].name, phoneBook[i].phone);
    }
}

// Function to remove an entry from the phone book
void removeEntry(PhoneBookEntry* phoneBook, int size, int index) {
    // Check if the phone book is empty
    if (size == 0) {
        printf("Phone book is empty.\n");
        return;
    }

    // Check if the index is valid
    if (index < 0 || index >= size) {
        printf("Invalid index.\n");
        return;
    }

    // Remove the entry from the phone book
    for (int i = index; i < size - 1; i++) {
        phoneBook[i] = phoneBook[i + 1];
    }
    size--;
}

// Main function
int main() {
    // Initialize the phone book
    PhoneBookEntry phoneBook[100];
    int size = 0;

    // Add entries to the phone book
    addEntry(phoneBook, size, "John", "555-1234");
    addEntry(phoneBook, size, "Jane", "555-5678");
    addEntry(phoneBook, size, "Bob", "555-9012");

    // Search for an entry in the phone book
    int index = searchEntry(phoneBook, size, "Jane");
    printf("Index of Jane: %d\n", index);

    // Print all entries in the phone book
    printEntries(phoneBook, size);

    // Remove an entry from the phone book
    removeEntry(phoneBook, size, index);

    // Print all entries in the phone book again
    printEntries(phoneBook, size);

    return 0;
}