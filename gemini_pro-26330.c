//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct phone_book_entry {
    char name[50];
    char phone_number[20];
} phone_book_entry;

typedef struct phone_book {
    int num_entries;
    phone_book_entry *entries;
} phone_book;

phone_book *create_phone_book() {
    phone_book *book = malloc(sizeof(phone_book));
    if (book == NULL) {
        return NULL;
    }
    book->num_entries = 0;
    book->entries = NULL;
    return book;
}

void free_phone_book(phone_book *book) {
    if (book == NULL) {
        return;
    }
    if (book->entries != NULL) {
        free(book->entries);
    }
    free(book);
}

int add_entry_to_phone_book(phone_book *book, char *name, char *phone_number) {
    if (book == NULL) {
        return -1;
    }
    phone_book_entry *new_entry = malloc(sizeof(phone_book_entry));
    if (new_entry == NULL) {
        return -1;
    }
    strcpy(new_entry->name, name);
    strcpy(new_entry->phone_number, phone_number);
    book->num_entries++;
    book->entries = realloc(book->entries, sizeof(phone_book_entry) * book->num_entries);
    if (book->entries == NULL) {
        free(new_entry);
        return -1;
    }
    book->entries[book->num_entries - 1] = *new_entry;
    free(new_entry);
    return 0;
}

int find_entry_in_phone_book(phone_book *book, char *name) {
    if (book == NULL) {
        return -1;
    }
    for (int i = 0; i < book->num_entries; i++) {
        if (strcmp(book->entries[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int remove_entry_from_phone_book(phone_book *book, char *name) {
    if (book == NULL) {
        return -1;
    }
    int index = find_entry_in_phone_book(book, name);
    if (index == -1) {
        return -1;
    }
    for (int i = index; i < book->num_entries - 1; i++) {
        book->entries[i] = book->entries[i + 1];
    }
    book->num_entries--;
    book->entries = realloc(book->entries, sizeof(phone_book_entry) * book->num_entries);
    return 0;
}

void print_phone_book(phone_book *book) {
    if (book == NULL) {
        return;
    }
    for (int i = 0; i < book->num_entries; i++) {
        printf("%s: %s\n", book->entries[i].name, book->entries[i].phone_number);
    }
}

int main() {
    phone_book *book = create_phone_book();
    if (book == NULL) {
        printf("Error creating phone book.\n");
        return 1;
    }
    int result = add_entry_to_phone_book(book, "John Smith", "555-123-4567");
    if (result != 0) {
        printf("Error adding entry to phone book.\n");
        free_phone_book(book);
        return 1;
    }
    result = add_entry_to_phone_book(book, "Jane Doe", "555-234-5678");
    if (result != 0) {
        printf("Error adding entry to phone book.\n");
        free_phone_book(book);
        return 1;
    }
    print_phone_book(book);
    result = remove_entry_from_phone_book(book, "John Smith");
    if (result != 0) {
        printf("Error removing entry from phone book.\n");
        free_phone_book(book);
        return 1;
    }
    print_phone_book(book);
    free_phone_book(book);
    return 0;
}