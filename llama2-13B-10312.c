//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PHONE_BOOK_SIZE 100

// Define a structure to store a phone number and name
typedef struct {
    char name[50];
    char number[20];
} phone_entry_t;

// Function to print a cheerful message
void print_message(const char* message) {
    printf("🎉 %s 🎉\n", message);
}

// Function to add a new phone entry
void add_phone_entry(phone_entry_t* phone_book, int size, const char* name, const char* number) {
    if (size == PHONE_BOOK_SIZE) {
        printf("😱 Oops, phone book is full! 😱\n");
        return;
    }

    strcpy(phone_book[size].name, name);
    strcpy(phone_book[size].number, number);
    print_message("📞 New phone entry added! 📞");
    size++;
}

// Function to search for a phone entry
int search_phone_entry(phone_entry_t* phone_book, int size, const char* name) {
    int i;

    for (i = 0; i < size; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

// Function to delete a phone entry
void delete_phone_entry(phone_entry_t* phone_book, int size, int index) {
    if (index < 0 || index >= size) {
        printf("😱 Index out of bounds! 😱\n");
        return;
    }

    strcpy(phone_book[index].name, "");
    strcpy(phone_book[index].number, "");
    print_message("📲 Phone entry deleted! 📲");
}

int main() {
    phone_entry_t phone_book[PHONE_BOOK_SIZE];
    int size = 0;

    // Add some phone entries
    add_phone_entry(phone_book, size, "Alice", "1234567890");
    add_phone_entry(phone_book, size, "Bob", "9876543210");
    add_phone_entry(phone_book, size, "Charlie", "5678901234");

    // Search for a phone entry
    int index = search_phone_entry(phone_book, size, "Alice");
    if (index != -1) {
        printf("Found Alice's phone number: %s\n", phone_book[index].number);
    } else {
        printf("Phone entry not found 😔\n");
    }

    // Delete a phone entry
    delete_phone_entry(phone_book, size, 1);

    return 0;
}